module;

#include <gst/gst.h>

export module media.CapturePipeline;

import std;
import logger;
import media.core.raii;
import media.CaptureSession;
import media.PipelineBuilder;
import media.VideoEncoder;

export namespace media
{

class CapturePipeline
{
public:
    CapturePipeline()
    {
        logger::info("[CapturePipeline] Initializing Gstreamer.");
        gst_init(nullptr, nullptr);

        auto sessionInfo = CaptureSession::request();
        if (not sessionInfo)
        {
            throw std::runtime_error("[CapturePipeline] Failed to obtain capture session.");
        }

        auto videoEncoder = VideoEncoder::getBestWithProperties();
        if (not videoEncoder)
        {
            throw std::runtime_error("[CapturePipeline] No video encoder available");
        }

        core::raii::GstPipelineElementPtr pipeline = PipelineBuilder::build(*sessionInfo, *videoEncoder);
        if (not pipeline)
        {
            throw std::runtime_error("[CapturePipeline] Pipeline creation failed.");
        }

        core::raii::GMainLoopPtr mainLoop{ g_main_loop_new(nullptr, FALSE) };
        if (not mainLoop)
        {
            throw std::runtime_error("[CapturePipeline] Failed to create GLib main loop.");
        }

        const GstStateChangeReturn state = gst_element_set_state(pipeline.get(), GST_STATE_PLAYING);
        if (state == GST_STATE_CHANGE_FAILURE)
        {
            throw std::runtime_error("[CapturePipeline] Failed to set pipeline to PLAYING.");
        }

        mediaThread = std::jthread(
            [
                sessionKeepAlive = std::move(sessionInfo->keepAlive),
                pipeline = std::move(pipeline),
                mainLoop = std::move(mainLoop)
            ](std::stop_token stopToken) {
                std::stop_callback stopCallback(
                    stopToken,
                    [loop = mainLoop.get()] {
                        logger::info("[CapturePipeline] Stopping main media loop.");
                        g_main_loop_quit(loop);
                    }
                );

                logger::info("[CapturePipeline] Starting main media loop.");
                g_main_loop_run(mainLoop.get());
                logger::info("[CapturePipeline] Releasing media resources.");
            }
        );

        logger::info("[CapturePipeline] Screen-sharing pipeline started.");
    }

    ~CapturePipeline() = default;

    CapturePipeline(const CapturePipeline&) = delete;
    CapturePipeline& operator=(const CapturePipeline&) = delete;
    CapturePipeline(CapturePipeline&&) = delete;
    CapturePipeline& operator=(CapturePipeline&&) = delete;

private:
    std::jthread mediaThread;
};

}
