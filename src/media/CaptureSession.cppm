export module media.CaptureSession;

import std;
import logger;
import media.core.raii.fmt;
import media.Platform;

export namespace media
{

class CaptureSession
{
public:
    struct Info
    {
    private:
        struct Stream
        {
            std::string source;
        };

    public:
        Stream video;
        Stream audio;
        std::shared_ptr<const void> keepAlive;
    };

    CaptureSession() = delete;

    [[nodiscard]] static std::optional<Info> request()
    {
        logger::info("[CaptureSession] Requesting capture session.");

        auto captureSession = Platform::requestScreenCapture();
        if (not captureSession)
        {
            return std::nullopt;
        }

        return Info{
#ifdef __linux__
            .video = { .source = std::format("pipewiresrc fd={} path={} do-timestamp=true", captureSession->pipewireFd, captureSession->pipewireNodeId) },
            .audio = { .source = "pipewiresrc path=\"@DEFAULT_AUDIO_SINK@\" stream-properties=\"props,stream.capture.sink=true\" do-timestamp=true" },
#else
            .video = { .source = std::format("d3d11screencapturesrc monitor-handle={} show-cursor=true", captureSession->monitorHandle) },
            .audio = { .source = "wasapi2src loopback=true" },
#endif
            .keepAlive = std::make_shared<decltype(captureSession)>(std::move(captureSession))
        };
    }
};

}
