export module media.core.raii.fmt;

#ifdef __linux__
import std;
import media.core.raii;

template <class T, T Invalid, auto CloseFn>
struct std::formatter<
    media::core::raii::ScopedHandle<T, Invalid, CloseFn>
> : std::formatter<T>
{
    auto format(const auto& handle, std::format_context& ctx) const
    {
        return handle
               ? std::formatter<T>::format(handle.get(), ctx)
               : std::format_to(ctx.out(), "invalid scoped handle");
    }
};
#endif
