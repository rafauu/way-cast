export module media.Platform;

import std;
import media.core.raii;

namespace media
{

class Xdp
{
public:
    struct ScreenCaptureSession
    {
        core::raii::ScopedFd pipewireFd;
        std::uint32_t pipewireNodeId{};
        core::raii::XdpSessionPtr session;

        ~ScreenCaptureSession() = default;
    };

    [[nodiscard]] static std::unique_ptr<ScreenCaptureSession> requestScreenCapture();
};

export using Platform = Xdp;

}
