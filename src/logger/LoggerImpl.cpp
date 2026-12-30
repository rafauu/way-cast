#include "quill/Backend.h"
#include "quill/Frontend.h"
#include "quill/LogFunctions.h"
#include "quill/Logger.h"
#include "quill/sinks/ConsoleSink.h"

#include <string_view>

namespace
{
quill::Logger* loggerInstance = nullptr;
}

extern "C"
{

void quill_initialize()
{
    quill::Backend::start();

    loggerInstance = quill::Frontend::create_or_get_logger(
        "waycast",
        quill::Frontend::create_or_get_sink<quill::ConsoleSink>(
            "waycast_console"
        ),
        quill::PatternFormatterOptions{
            "%(time) [%(thread_id)] LOG_%(log_level:<9) %(message)"
        }
    );

    loggerInstance->set_log_level(quill::LogLevel::Debug);
}

void quill_shutdown()
{
    if (loggerInstance)
    {
        quill::Backend::stop();
        loggerInstance = nullptr;
    }
}

void quill_write(int level, std::string_view message)
{
    if (not loggerInstance)
    {
        return;
    }

    switch (level)
    {
        case 0:
            quill::tracel3(loggerInstance, "{}", message);
            break;

        case 1:
            quill::debug(loggerInstance, "{}", message);
            break;

        case 2:
            quill::info(loggerInstance, "{}", message);
            break;

        case 3:
            quill::warning(loggerInstance, "{}", message);
            break;

        case 4:
            quill::error(loggerInstance, "{}", message);
            break;

        case 5:
            quill::critical(loggerInstance, "{}", message);
            break;
    }
}

}
