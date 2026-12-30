module media.Platform;

import logger;

extern "C"
{
std::optional<std::uintptr_t> win32_select_monitor();
}

namespace media
{

std::optional<Win32::SessionData> Win32::requestScreenCapture()
{
    logger::info("[Win32] Opening monitor selection dialog.");

    return win32_select_monitor()
        .transform([](std::uintptr_t monitorHandle) {
            logger::info("[Win32] Selected monitor handle: {}", monitorHandle);

            return Win32::SessionData{
                .monitorHandle = monitorHandle
            };
        })
        .or_else([] {
            logger::warning("[Win32] Monitor selection cancelled.");

            return std::optional<Win32::SessionData>{};
        });
}

}
