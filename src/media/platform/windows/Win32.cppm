export module media.Platform;

import std;

namespace media
{

class Win32
{
public:
    struct SessionData
    {
        std::uintptr_t monitorHandle{};
    };

    [[nodiscard]] static std::optional<SessionData> requestScreenCapture();
};

export using Platform = Win32;

}
