module;

#include <gst/gst.h>
#ifdef __linux__
#include <libportal/portal.h>
#include <libportal/session.h>
#include <unistd.h>
#endif

export module media.core.raii;

import std;

namespace media::core::raii::detail
{

template <auto... Fns>
struct CascadingDeleter
{
    static void operator()(auto* ptr) noexcept
    {
        if (ptr)
        {
            (Fns(ptr), ...);
        }
    }
};

constexpr auto setPipelineNull = [] (auto* ptr) noexcept {
    gst_element_set_state(ptr, GST_STATE_NULL);
};

#ifdef __linux__
constexpr auto closeFd = [] (int fd) noexcept {
    if (fd >= 0)
    {
        ::close(fd);
    }
};

#endif

}

export namespace media::core::raii
{

using GMainLoopPtr = std::unique_ptr<GMainLoop,
    detail::CascadingDeleter<
        g_main_loop_unref
    >
>;

using GErrorPtr = std::unique_ptr<GError,
    detail::CascadingDeleter<
        g_error_free
    >
>;

using GstPipelineElementPtr = std::unique_ptr<GstElement,
    detail::CascadingDeleter<
        detail::setPipelineNull,
        gst_object_unref
    >
>;

using GstElementFactoryPtr = std::unique_ptr<GstElementFactory,
    detail::CascadingDeleter<
        gst_object_unref
    >
>;

#ifdef __linux__
using XdpSessionPtr = std::unique_ptr<XdpSession,
    detail::CascadingDeleter<
        g_object_unref
    >
>;

template <class T, T Invalid, auto CloseFn>
class ScopedHandle
{
public:
    constexpr ScopedHandle() noexcept = default;

    ~ScopedHandle() noexcept
    {
        reset();
    }

    ScopedHandle(const ScopedHandle&) = delete;
    ScopedHandle& operator=(const ScopedHandle&) = delete;
    ScopedHandle(ScopedHandle&&) = delete;
    ScopedHandle& operator=(ScopedHandle&&) = delete;

    void reset(T next = Invalid) noexcept
    {
        if (value_ != Invalid)
        {
            CloseFn(value_);
        }
        value_ = next;
    }

    [[nodiscard]] constexpr T get() const noexcept
    {
        return value_;
    }

    [[nodiscard]] constexpr explicit operator bool() const noexcept
    {
        return value_ != Invalid;
    }

private:
    T value_{Invalid};
};

using ScopedFd = ScopedHandle<int, -1, detail::closeFd>;
#endif

}
