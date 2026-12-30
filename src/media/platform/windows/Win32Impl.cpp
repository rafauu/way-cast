#define NOMINMAX
#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <commctrl.h>

#include <vector>
#include <string>
#include <optional>
#include <cstdint>
#include <ranges>
#include <format>
#include <chrono>

namespace
{

struct MonitorInfo
{
    HMONITOR handle;
    std::wstring name;
    RECT bounds;
    bool primary;
};

[[nodiscard]] BOOL CALLBACK enumerateMonitor(
    HMONITOR monitor,
    HDC,
    LPRECT,
    LPARAM data
)
{
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);

    if (GetMonitorInfoW(monitor, &info))
    {
        auto& monitors = *reinterpret_cast<std::vector<MonitorInfo>*>(data);
        monitors.push_back({
            .handle = monitor,
            .name = info.szDevice,
            .bounds = info.rcMonitor,
            .primary = (info.dwFlags & MONITORINFOF_PRIMARY) != 0
        });
    }

    return TRUE;
}

[[nodiscard]] std::vector<MonitorInfo> getMonitors()
{
    std::vector<MonitorInfo> monitors;

    EnumDisplayMonitors(
        nullptr,
        nullptr,
        enumerateMonitor,
        reinterpret_cast<LPARAM>(&monitors)
    );

    return monitors;
}

[[nodiscard]] auto getLabels(const auto& monitors)
{
    return monitors
        | std::views::transform([](const auto& monitor) {
            return std::format(
                L"{} — {}x{}{}",
                monitor.name,
                monitor.bounds.right - monitor.bounds.left,
                monitor.bounds.bottom - monitor.bounds.top,
                monitor.primary ? L" (Primary)" : L""
            );
        })
        | std::ranges::to<std::vector>();
}

[[nodiscard]] auto getButtons(const auto& labels)
{
    return labels
        | std::views::enumerate
        | std::views::transform([](const auto& entry) {
            const auto& [i, label] = entry;

            return TASKDIALOG_BUTTON{
                .nButtonID = static_cast<int>(i + 1),
                .pszButtonText = label.c_str()
            };
        })
        | std::ranges::to<std::vector>();
}

[[nodiscard]] auto prepareConfig(const auto& buttons)
{
    TASKDIALOGCONFIG config{};

    config.cbSize = sizeof(config);
    config.hwndParent = GetForegroundWindow();
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_CALLBACK_TIMER;
    config.pfCallback = [](HWND hwnd, UINT notification, WPARAM wParam, LPARAM, LONG_PTR) {
        static constexpr auto timeout = std::chrono::seconds{10};
        if (notification == TDN_TIMER and std::chrono::milliseconds{wParam} >= timeout)
        {
            SendMessageW(hwnd, TDM_CLICK_BUTTON, IDCANCEL, 0);
        }
        return S_OK;
    };
    config.pszWindowTitle = L"Way-Cast";
    config.pszMainInstruction = L"Select a monitor to share";
    config.pszContent = L"Choose the display you want to capture.";
    config.cRadioButtons = static_cast<UINT>(buttons.size());
    config.pRadioButtons = buttons.data();
    config.nDefaultRadioButton = 1;
    config.dwCommonButtons = TDCBF_OK_BUTTON | TDCBF_CANCEL_BUTTON;

    return config;
}
[[nodiscard]] std::optional<std::uintptr_t> handleTaskDialog(const auto& config, const auto& monitors)
{
    int selectedButton = 0;
    int selectedRadio = 0;

    const auto result = TaskDialogIndirect(
        &config,
        &selectedButton,
        &selectedRadio,
        nullptr
    );

    if (FAILED(result) or
        selectedButton != IDOK or
        selectedRadio <= 0)
    {
        return std::nullopt;
    }

    const auto index = static_cast<std::size_t>(selectedRadio - 1);

    if (index >= monitors.size())
    {
        return std::nullopt;
    }

    return reinterpret_cast<std::uintptr_t>(
        monitors[index].handle
    );
}

}

extern "C"
{

std::optional<std::uintptr_t> win32_select_monitor()
{
    const auto monitors = getMonitors();

    if (monitors.empty())
    {
        return std::nullopt;
    }

    const auto labels = getLabels(monitors);
    const auto buttons = getButtons(labels);
    const auto config = prepareConfig(buttons);

    return handleTaskDialog(config, monitors);
}

}
