// ==WindhawkMod==
// @id              oled-shell
// @name            OLED Shell (Taskbar Widgets + Start Glass Motion)
// @description     Unified Windows 11 taskbar weather & SMTC media widgets, cursor auto-hide, and compact Start/Search glass motion.
// @version         2.0.0
// @author          Custom
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @include         SearchHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lwindowsapp -lwinhttp -luser32 -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# OLED Shell (Taskbar Widgets + Start Glass Motion)

Lean, native WinRT XAML shell suite in a single mod with **0% idle CPU**:
- **Explorer (`explorer.exe`)**: Event-driven SMTC media controls & weather widget injected directly into the Windows 11 taskbar (`Taskbar.TaskbarFrame > Grid#RootGrid`) with zero `InitializeXamlDiagnosticsEx` conflict with Taskbar Styler, plus fail-safe idle cursor auto-hide.
- **Start Menu (`StartMenuExperienceHost.exe`)**: Smooth fade animation for the compact Start bar while keeping native Windows slide, focus, and dismissal intact.
- **Search (`SearchHost.exe`)**: Hides recent items on empty search (showing only the compact search bar until you type) without deleting Windows search history.
- **Live customization**: Toggle styles, widgets, animations, rain forecast hours, time format, and Start behavior without restarting Explorer.
- **Clean unload**: Restores stock visuals and removes hooks cleanly in `Wh_ModUninit()`.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showWeather: true
  $name: Weather — Show taskbar widget
- showLocation: true
  $name: Weather — Show location alongside temperature
- locationLabel: ""
  $name: Weather — Location label override (optional)
  $description: Manual label (e.g., "Seattle, WA"). Leave blank to auto-detect from geojs.io once and cache.
- latitude: ""
  $name: Weather — Latitude (optional)
  $description: Decimal degrees (e.g., 47.606). Leave blank with Auto location enabled.
- longitude: ""
  $name: Weather — Longitude (optional)
  $description: Decimal degrees (e.g., -122.332). Leave blank with Auto location enabled.
- autoLocation: true
  $name: Weather — Auto-detect approximate location (once)
  $description: Used only when latitude/longitude are blank. Queries geojs.io once and caches coordinates.
- units: metric
  $name: Weather — Units
  $options:
  - metric: Celsius (km/h)
  - imperial: Fahrenheit (mph)
- weatherIntervalMinutes: 30
  $name: Weather — Refresh interval (minutes)
  $description: Clamped between 15 and 120 minutes to minimize background wakeups.
- showRainForecast: true
  $name: Weather — Show hourly rain forecast
- rainForecastHours: 6
  $name: Weather — Rain forecast hours
  $description: Number of upcoming hours to display (clamped between 4 and 8).
- timeFormat: auto
  $name: Weather — Hour label format
  $options:
  - auto: Follow Windows locale
  - 12h: 12-hour (8PM)
  - 24h: 24-hour (20:00)
- showFeelsLike: true
  $name: Weather — Show Feels like tile
- showHighLow: true
  $name: Weather — Show High / Low tile
- showHumidity: true
  $name: Weather — Show Humidity tile
- showWind: true
  $name: Weather — Show Wind tile

- showMedia: true
  $name: Media — Show taskbar widget
- hideMediaWhenIdle: true
  $name: Media — Hide when stopped (keep paused visible)
- taskbarControls: playPauseOnly
  $name: Media — Taskbar inline buttons
  $options:
  - playPauseOnly: Play / Pause only
  - prevPlayNext: Previous / Play / Next
  - none: None (hover popup only)
- showTaskbarArtwork: true
  $name: Media — Show artwork in taskbar widget
- showTaskbarSubtitle: true
  $name: Media — Show artist/app second line on taskbar
- mediaScrollAction: skipTracks
  $name: Media — Scroll wheel action
  $options:
  - skipTracks: Previous / Next track
  - volume: Adjust system volume
- clickTitleAction: openPopup
  $name: Media — Click track title action
  $description: Ctrl+click always focuses the playing app.
  $options:
  - openPopup: Open hover popup
  - focusApp: Focus playing app
- showSeekBar: true
  $name: Media — Show seek bar in popup
- showOutputMeter: true
  $name: Media — Show live audio level graph in popup
- showShuffleRepeat: true
  $name: Media — Show Shuffle and Repeat in popup
- showPlayerSwitcher: true
  $name: Media — Show player switcher chips in popup
- maxTitleWidth: 180
  $name: Media — Maximum track title width (px)

- taskbarButtonStyle: windows
  $name: Appearance — Taskbar button style
  $options:
  - windows: Windows 11 native (4px radius, 40px height)
  - pill: Rounded pill (16px radius, 32px height)
- popupStyle: winui
  $name: Appearance — Popup style
  $options:
  - winui: WinUI 3 (8px shell / 4px controls)
  - rounded: Soft rounded (16px shell / 11px controls)
- hoverOnlyBackground: true
  $name: Appearance — Show widget background on hover only
- widgetOrder: weatherFirst
  $name: Appearance — Taskbar widget order
  $options:
  - weatherFirst: Weather then Media
  - mediaFirst: Media then Weather
- leftMargin: 12
  $name: Appearance — Left margin from taskbar edge (px)
- popupAnimations: true
  $name: Behavior — Animate hover popups
- popupOpenDelayMs: 190
  $name: Behavior — Popup hover open delay (ms)
  $description: Clamped between 0 and 500 ms.
- instantPopupSwitch: true
  $name: Behavior — Instant switch between weather and media popups
- centerMediaPopup: true
  $name: Behavior — Center media popup over the media widget

- enableStartMotion: true
  $name: Start Menu — Fade compact Start bar on open/close
- showStartRecent: false
  $name: Start Menu — Show recent items when search is empty
  $description: Leave off to show only the search bar until you type. Does not delete Windows search history.
- compactBarHeight: 56
  $name: Start Menu — Compact search bar height (px)
  $description: Clamped between 40 and 120 px.
- compactBarRadius: 18
  $name: Start Menu — Compact search bar corner radius (px)
  $description: Clamped between 0 and 32 px.

- cursorAutoHide: true
  $name: OLED — Auto-hide mouse cursor when idle
  $description: Hides system cursors after idle timeout with zero hook overhead while visible; restores instantly on mouse move or click.
- cursorIdleSeconds: 5
  $name: OLED — Cursor idle timeout (seconds)
  $description: Clamped between 1 and 300 seconds.
- keepTaskbarHiddenOnStart: true
  $name: OLED — Keep auto-hidden taskbar hidden when Start Menu opens
  $description: Blocks Start Menu/Search from forcing an auto-hidden taskbar open (moving the mouse to the bottom edge still reveals it).
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#undef GetCurrentTime

#include <windows.h>
#include <winhttp.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>

// Windhawk's MinGW endpointvolume.h only forward-declares this SDK interface.
#ifndef __IAudioMeterInformation_INTERFACE_DEFINED__
struct IAudioMeterInformation : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT32, float*) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD*) = 0;
};
__CRT_UUID_DECL(IAudioMeterInformation, 0xc02216f6, 0x8c67, 0x4b5b, 0x9d, 0x00, 0xd0, 0x08, 0xe7, 0x3e, 0x00, 0x64)
#endif

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Media.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cwchar>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::Media::Control;
using namespace winrt::Windows::UI;
using namespace winrt::Windows::UI::Core;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Media;

void WINAPI InstallSearchHookOnUiThread(PVOID);
namespace { struct Settings; Settings SnapshotSettings(); }

namespace {

constexpr wchar_t kRootWidgetName[] = L"OledShellLeftWidget";
constexpr wchar_t kCacheCoordsKey[] = L"cachedCoordsV1";
constexpr wchar_t kCacheLocationKey[] = L"cachedLocationV1";
constexpr UINT kWmAttachTaskbar = WM_APP + 0x51;

// --- Settings & Shared State ------------------------------------------------

enum class ProcessRole {
    Other,
    Explorer,
    StartMenu,
    SearchHost,
};

ProcessRole g_processRole = ProcessRole::Other;

struct Settings {
    // Weather
    bool showWeather = true;
    bool showLocation = true;
    std::wstring locationLabel;
    std::wstring latitude;
    std::wstring longitude;
    bool autoLocation = true;
    bool imperial = false;
    int weatherIntervalMinutes = 30;
    bool showRainForecast = true;
    int rainForecastHours = 6;
    std::wstring timeFormat = L"auto";
    bool showFeelsLike = true;
    bool showHighLow = true;
    bool showHumidity = true;
    bool showWind = true;
    // Media
    bool showMedia = true;
    bool hideMediaWhenIdle = true;
    std::wstring taskbarControls = L"playPauseOnly";
    bool showTaskbarArtwork = true;
    bool showTaskbarSubtitle = true;
    bool scrollAdjustsVolume = false;
    bool focusOnTitleClick = false;
    bool showSeekBar = true;
    bool showOutputMeter = true;
    bool showShuffleRepeat = true;
    bool showPlayerSwitcher = true;
    double maxTitleWidth = 180.0;
    // Appearance & Behavior
    bool pillStyle = false;
    bool roundedPopups = false;
    bool hoverOnlyBackground = true;
    bool mediaFirst = false;
    double leftMargin = 12.0;
    bool popupAnimations = true;
    int popupOpenDelayMs = 190;
    bool instantPopupSwitch = true;
    bool centerMediaPopup = true;
    // Start Menu & Search
    bool enableStartMotion = true;
    bool showStartRecent = false;
    int compactBarHeight = 56;
    int compactBarRadius = 18;
    // OLED
    bool cursorAutoHide = true;
    int cursorIdleSeconds = 5;
    bool keepTaskbarHiddenOnStart = true;
};

using PlaybackStatus = GlobalSystemMediaTransportControlsSessionPlaybackStatus;
using RepeatMode = winrt::Windows::Media::MediaPlaybackAutoRepeatMode;

constexpr RepeatMode NextRepeatMode(RepeatMode mode) {
    switch (mode) {
        case RepeatMode::None: return RepeatMode::List;
        case RepeatMode::List: return RepeatMode::Track;
        default: return RepeatMode::None;
    }
}

struct SessionEntry {
    std::wstring appId;
    size_t slot = 0;
    std::wstring label;
    bool playing = false;
    bool selected = false;
};

struct MediaSnapshot {
    bool hasSession = false;
    PlaybackStatus status = PlaybackStatus::Closed;
    bool canShuffle = false, canRepeat = false, shuffled = false;
    bool canPrevious = false, canNext = false;
    RepeatMode repeat = RepeatMode::None;
    std::wstring title;
    std::wstring artist;
    std::wstring album;
    std::wstring appId;
    uint64_t track = 0;
    double start = 0, end = 0, position = 0, rate = 0;
    DateTime updated{};
    winrt::Windows::Storage::Streams::InMemoryRandomAccessStream artwork{nullptr};
    std::vector<SessionEntry> sessions;
};

struct HourRain {
    std::wstring label;
    int chance = 0;
};

struct WeatherSnapshot {
    bool valid = false;
    bool failed = false;
    bool imperial = false;
    bool isDay = true;
    int code = 0;
    double temp = 0.0;
    bool hasFeels = false;
    bool hasHumidity = false;
    bool hasWind = false;
    double feelsLike = 0.0;
    double humidity = 0.0;
    double windSpeed = 0.0;
    bool hasDaily = false;
    double tempMax = 0.0;
    double tempMin = 0.0;
    bool hasRain = false;
    int rainChanceMax = 0;
    std::vector<HourRain> rainHours;
    std::wstring location;
    std::wstring tooltip;
};

enum class MediaCommand {
    None,
    Previous,
    TogglePlayPause,
    Next,
    Shuffle,
    Repeat,
    FocusApp,
    SelectSession,
};

std::mutex g_settingsMutex;
Settings g_settings;

std::mutex g_stateMutex;
MediaSnapshot g_mediaSnapshot;
WeatherSnapshot g_weatherSnapshot;
MediaCommand g_pendingMediaCommand = MediaCommand::None;
uint64_t g_commandTrack = 0;
bool g_requestPause = false;
bool g_hasPreferredSession = false;
std::wstring g_preferredAppId;
size_t g_preferredSlot = 0;
std::wstring g_pendingSessionAppId;
size_t g_pendingSessionSlot = 0;
struct SeekRequest {
    uint64_t track = 0;
    double position = 0;
};
SeekRequest g_pendingSeek;
uint64_t g_seekHoldTrack = 0;
double g_seekHoldPos = 0;
ULONGLONG g_seekHoldUntil = 0;
std::atomic<bool> g_timelineVisible{false};
std::atomic<bool> g_cardVisible{false};

std::atomic<bool> g_unloading{false};
std::atomic<bool> g_attached{false};

HANDLE g_stopEvent = nullptr;
HANDLE g_mediaEvent = nullptr;
HANDLE g_weatherEvent = nullptr;
HANDLE g_commandEvent = nullptr;
HANDLE g_levelEvent = nullptr;
std::atomic<float> g_outputPeak{0};
HANDLE g_workerThread = nullptr;
HANDLE g_cursorEvent = nullptr;
HANDLE g_cursorThread = nullptr;
HWINEVENTHOOK g_fgEventHook = nullptr;
HWINEVENTHOOK g_searchLocHook = nullptr;
DWORD g_searchHookPid = 0;
std::atomic<bool> g_cursorsHidden{false};
std::atomic<bool> g_mouseMovedWhileHidden{false};

// --- Taskbar XAML Root Symbols (zero conflict with Taskbar Styler) ----------

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void* outSharedPtr);
using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void* outSharedPtr);
using TaskbarHost_FrameHeight_t = int(WINAPI*)(void* pThis);
using Std_Ref_Decref_t = void(WINAPI*)(void* pThis);
using TrayUI_StartTaskbar_t = void(WINAPI*)(void* pThis);
using TrayUI_Unhide_t = void(WINAPI*)(void* pThis, int trayUnhideFlags, int unhideRequest);

void* CTaskBand_ITaskListWndSite_vftable = nullptr;
void* CSecondaryTaskBand_ITaskListWndSite_vftable = nullptr;
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original = nullptr;
TaskbarHost_FrameHeight_t TaskbarHost_FrameHeight_Original = nullptr;
Std_Ref_Decref_t Std_Ref_Decref_Original = nullptr;
TrayUI_StartTaskbar_t TrayUI_StartTaskbar_Original = nullptr;
TrayUI_Unhide_t TrayUI_Unhide_Original = nullptr;
BOOL(WINAPI* PermitAutoHide_Original)(void*) = nullptr;

// --- UI Refs (UI thread only, cleared in Wh_ModUninit) ----------------------

[[clang::no_destroy]] CoreDispatcher g_dispatcher{nullptr};
[[clang::no_destroy]] winrt::weak_ref<Panel> g_parentPanel;
[[clang::no_destroy]] StackPanel g_rootWidget{nullptr};
[[clang::no_destroy]] Button g_weatherButton{nullptr};
[[clang::no_destroy]] Grid g_weatherHost{nullptr};
[[clang::no_destroy]] StackPanel g_weatherContent{nullptr};
[[clang::no_destroy]] Border g_weatherHoverBg{nullptr};
[[clang::no_destroy]] TextBlock g_weatherGlyph{nullptr};
[[clang::no_destroy]] TextBlock g_weatherText{nullptr};
struct RainBar {
    StackPanel slot{nullptr};
    ColumnDefinition col{nullptr};
    Border fill{nullptr};
    TextBlock pct{nullptr};
    TextBlock hour{nullptr};
};
struct WeatherCard {
    TextBlock glyph{nullptr}, temperature{nullptr}, condition{nullptr}, location{nullptr};
    TextBlock feels{nullptr}, range{nullptr}, humidity{nullptr}, wind{nullptr};
    Border feelsTile{nullptr}, rangeTile{nullptr}, humidityTile{nullptr}, windTile{nullptr};
    StackPanel row1{nullptr}, row2{nullptr}, tilesPanel{nullptr};
    Border rainCard{nullptr};
    TextBlock rainSummary{nullptr};
    std::array<RainBar, 8> rainBars{};
};
[[clang::no_destroy]] WeatherCard g_card;
[[clang::no_destroy]] Border g_mediaBorder{nullptr};
[[clang::no_destroy]] Grid g_mediaHost{nullptr};
[[clang::no_destroy]] StackPanel g_mediaContent{nullptr};
[[clang::no_destroy]] Border g_mediaHoverBg{nullptr};
[[clang::no_destroy]] StackPanel g_taskbarControlsRow{nullptr};
[[clang::no_destroy]] Button g_taskbarPrevBtn{nullptr};
[[clang::no_destroy]] Button g_taskbarPlayBtn{nullptr};
[[clang::no_destroy]] Button g_taskbarNextBtn{nullptr};
[[clang::no_destroy]] FontIcon g_playPauseIcon{nullptr};
[[clang::no_destroy]] TextBlock g_mediaTitle{nullptr};
[[clang::no_destroy]] std::vector<Button::Click_revoker> g_buttonClicks;
[[clang::no_destroy]] std::vector<Button::Click_revoker> g_switcherClicks;
[[clang::no_destroy]] UIElement::PointerWheelChanged_revoker g_mediaWheel;
[[clang::no_destroy]] std::vector<Border> g_switcherChips;
[[clang::no_destroy]] Border g_mediaBadge{nullptr};
[[clang::no_destroy]] Canvas g_outputMeterCanvas{nullptr};
[[clang::no_destroy]] ScrollViewer g_switcherScroll{nullptr};
[[clang::no_destroy]] bool g_lastMediaFirst = false;
struct HoverCard {
    FrameworkElement anchor{nullptr};
    Border hoverBg{nullptr};
    Border shell{nullptr};
    CompositeTransform shellTransform{nullptr};
    Primitives::Popup flyout{nullptr};
    DispatcherTimer timer{nullptr};
    Animation::Storyboard hoverAnim{nullptr};
    Animation::Storyboard popupAnim{nullptr};
    winrt::event_token popupAnimDone{};
    winrt::event_token tick{}, enter{}, exit{}, shellEnter{}, shellExit{}, closed{}, resized{};
    RECT anchorRect{};
    RECT popupRect{};
    double scale = 1;
    ULONGLONG outsideSince = 0;
    bool opening = false;
    bool hoverShown = false;
    bool isClosing = false;
    bool pointerInPopup = false;
    bool pointerInAnchor = false;
    bool dragInCard = false;
    bool wasLbtnDown = false;

    void StopPopupAnim() {
        if (popupAnim) {
            try {
                if (popupAnimDone) {
                    popupAnim.Completed(popupAnimDone);
                    popupAnimDone = {};
                }
                popupAnim.Stop();
            } catch (...) {}
            popupAnim = nullptr;
        }
    }

    void AnimatePopup(bool show) {
        if (!shell || !shellTransform) return;
        if (!SnapshotSettings().popupAnimations) {
            StopPopupAnim();
            isClosing = false;
            shell.IsHitTestVisible(show);
            shell.Opacity(show ? 1.0 : 0.0);
            shellTransform.ScaleX(1.0);
            shellTransform.ScaleY(1.0);
            shellTransform.TranslateY(0.0);
            if (show) {
                if (flyout && flyout.IsOpen() && timer && !timer.IsEnabled()) {
                    timer.Interval(std::chrono::milliseconds(50));
                    timer.Start();
                }
                AnimateHover(true);
            } else {
                AnimateHover(false);
                if (flyout && flyout.IsOpen()) flyout.IsOpen(false);
            }
            return;
        }
        try {
            StopPopupAnim();
            isClosing = !show;
            shell.IsHitTestVisible(show);

            if (show) {
                if (flyout && flyout.IsOpen() && timer && !timer.IsEnabled()) {
                    timer.Interval(std::chrono::milliseconds(50));
                    timer.Start();
                }
                AnimateHover(true);
            } else {
                AnimateHover(false);
            }

            auto duration = DurationHelper::FromTimeSpan(
                std::chrono::milliseconds(show ? 180 : 130));
            Animation::CubicEase ease;
            ease.EasingMode(show ? Animation::EasingMode::EaseOut
                                 : Animation::EasingMode::EaseIn);

            auto addAnim = [&](DependencyObject const& target, PCWSTR prop, double to) {
                Animation::DoubleAnimation a;
                a.To(to);
                a.Duration(duration);
                a.EasingFunction(ease);
                Animation::Storyboard::SetTarget(a, target);
                Animation::Storyboard::SetTargetProperty(a, prop);
                return a;
            };

            Animation::Storyboard sb;
            sb.Children().Append(addAnim(shell, L"Opacity", show ? 1.0 : 0.0));
            sb.Children().Append(addAnim(shellTransform, L"ScaleX", show ? 1.0 : 0.96));
            sb.Children().Append(addAnim(shellTransform, L"ScaleY", show ? 1.0 : 0.96));
            sb.Children().Append(addAnim(shellTransform, L"TranslateY", show ? 0.0 : 8.0));

            if (!show) {
                popupAnimDone = sb.Completed([this](auto const&, auto const&) {
                    if (!isClosing || !flyout) return;
                    isClosing = false;
                    if (flyout.IsOpen()) flyout.IsOpen(false);
                });
            }
            popupAnim = sb;
            sb.Begin();
        } catch (...) {
            isClosing = false;
            shell.Opacity(show ? 1.0 : 0.0);
            shellTransform.ScaleX(1.0);
            shellTransform.ScaleY(1.0);
            shellTransform.TranslateY(0.0);
            if (!show && flyout && flyout.IsOpen()) flyout.IsOpen(false);
        }
    }

    void AnimateHover(bool show) {
        Settings cfg = SnapshotSettings();
        double target = (show || !cfg.hoverOnlyBackground) ? 1.0 : 0.0;
        if (!hoverBg) return;
        if (hoverShown == (target > 0.5) && std::abs(hoverBg.Opacity() - target) < 0.01) return;
        hoverShown = target > 0.5;
        if (!cfg.popupAnimations) {
            if (hoverAnim) {
                try { hoverAnim.Stop(); } catch (...) {}
                hoverAnim = nullptr;
            }
            hoverBg.Opacity(target);
            return;
        }
        try {
            if (hoverAnim) hoverAnim.Stop();
            Animation::Storyboard sb;
            Animation::DoubleAnimation anim;
            anim.To(target);
            anim.Duration(DurationHelper::FromTimeSpan(
                std::chrono::milliseconds(target > 0.5 ? 140 : 200)));
            Animation::CubicEase ease;
            ease.EasingMode(Animation::EasingMode::EaseOut);
            anim.EasingFunction(ease);
            Animation::Storyboard::SetTarget(anim, hoverBg);
            Animation::Storyboard::SetTargetProperty(anim, L"Opacity");
            sb.Children().Append(anim);
            hoverAnim = sb;
            sb.Begin();
        } catch (...) {
            hoverBg.Opacity(target);
        }
    }

    void Close(bool immediate = false) {
        if (timer) timer.Stop();
        opening = false;
        dragInCard = false;
        pointerInPopup = false;
        if (!flyout || !flyout.IsOpen()) {
            StopPopupAnim();
            isClosing = false;
            AnimateHover(false);
            return;
        }
        if (immediate || g_unloading.load() || !SnapshotSettings().popupAnimations) {
            StopPopupAnim();
            isClosing = false;
            flyout.IsOpen(false);
            AnimateHover(false);
            return;
        }
        if (!isClosing) {
            AnimatePopup(false);
        }
    }

    void Schedule() {
        if (g_unloading.load() || !timer || flyout.IsOpen()) return;
        timer.Stop();
        int delayMs = SnapshotSettings().popupOpenDelayMs;
        if (delayMs <= 0) {
            opening = false;
            timer.Interval(std::chrono::milliseconds(1));
            opening = true;
            timer.Start();
            return;
        }
        opening = true;
        timer.Interval(std::chrono::milliseconds(delayMs));
        timer.Start();
    }

    void UpdatePopupBounds(double horizontalOffset, double verticalOffset, double width, double height) {
        RECT tray{};
        if (!GetWindowRect(FindWindowW(L"Shell_TrayWnd", nullptr), &tray)) return;
        LONG px = tray.left + LONG(horizontalOffset * scale);
        LONG py = tray.top + LONG(verticalOffset * scale);
        popupRect = {px, py, px + LONG(width * scale), py + LONG(height * scale)};
    }

    void RefreshBounds() {
        if (!anchor) return;
        try {
            RECT tray{};
            if (!GetWindowRect(FindWindowW(L"Shell_TrayWnd", nullptr), &tray) ||
                tray.bottom <= tray.top) {
                return;
            }
            auto root = anchor.XamlRoot();
            if (!root || !root.Content()) return;
            scale = root.RasterizationScale();
            auto origin = anchor.TransformToVisual(root.Content()).TransformPoint({0, 0});
            LONG ax = tray.left + LONG(origin.X * scale);
            LONG ay = tray.top + LONG(origin.Y * scale);
            anchorRect = {ax, ay, ax + LONG(anchor.ActualWidth() * scale), tray.bottom};
            if (flyout && flyout.IsOpen() && shell) {
                double w = shell.ActualWidth() > 0 ? shell.ActualWidth() : shell.DesiredSize().Width;
                double h = shell.ActualHeight() > 0 ? shell.ActualHeight() : shell.DesiredSize().Height;
                if (w > 0 && h > 0) {
                    UpdatePopupBounds(flyout.HorizontalOffset(), flyout.VerticalOffset(), w, h);
                }
            }
        } catch (...) {
        }
    }

    // 0 = inside, 1 = grazing edge (<= 24px), 2 = clearly outside
    int PointerZone() {
        RefreshBounds();
        POINT p{};
        if (!GetCursorPos(&p)) return 0;
        HWND under = WindowFromPoint(p);
        DWORD underPid = 0;
        if (under) GetWindowThreadProcessId(under, &underPid);
        bool overExplorer = (underPid == GetCurrentProcessId());

        RECT hitPopup = popupRect;
        InflateRect(&hitPopup, 4, 4);
        RECT safePopup = popupRect;
        InflateRect(&safePopup, 14, 14);
        if (PtInRect(&hitPopup, p) || (pointerInPopup && overExplorer && PtInRect(&safePopup, p))) {
            return 0;
        }
        if (PtInRect(&anchorRect, p)) return 0;
        if (popupRect.bottom > 0 && anchorRect.top > popupRect.bottom) {
            RECT bridge = {anchorRect.left - 8, popupRect.bottom,
                           anchorRect.right + 8, anchorRect.top};
            if (PtInRect(&bridge, p)) return 0;
        }

        // Grazing zone around popup, anchor, and crossing bridge.
        RECT grazePopup = popupRect;
        InflateRect(&grazePopup, 24, 24);
        RECT grazeAnchor = anchorRect;
        InflateRect(&grazeAnchor, 20, 12);
        if (PtInRect(&grazePopup, p) || PtInRect(&grazeAnchor, p)) return 1;
        return 2;
    }

    void Detach() {
        StopPopupAnim();
        if (hoverAnim) {
            try { hoverAnim.Stop(); } catch (...) {}
            hoverAnim = nullptr;
        }
        if (timer) {
            timer.Stop();
            timer.Tick(tick);
        }
        if (anchor) {
            anchor.PointerEntered(enter);
            anchor.PointerExited(exit);
        }
        if (shell) {
            shell.PointerEntered(shellEnter);
            shell.PointerExited(shellExit);
            shell.SizeChanged(resized);
        }
        if (flyout) flyout.Closed(closed);
        Close(true);
        *this = {};
    }
};
[[clang::no_destroy]] HoverCard g_weatherHover, g_mediaHover;
struct MediaPopup {
    Border cover{nullptr}, thumbnail{nullptr};
    TextBlock title{nullptr}, artist{nullptr}, state{nullptr}, source{nullptr}, subtitle{nullptr};
    Border dot{nullptr};
    StackPanel switcher{nullptr};
    std::wstring switcherKey;
    Shapes::Polyline line{nullptr};
    Shapes::Polygon fill{nullptr};
    std::array<float, 41> levels{};
    bool playing = false;
    bool hasArtwork = false;
    FontIcon playIcon{nullptr};
    Button prev{nullptr}, next{nullptr}, shuffle{nullptr}, repeat{nullptr};
    Grid timeline{nullptr};
    Slider slider{nullptr};
    TextBlock elapsed{nullptr}, duration{nullptr};
    winrt::event_token changed{};
    bool updating = false;
    uint64_t track = 0;
    ULONGLONG changedAt = 0;
};
[[clang::no_destroy]] MediaPopup g_popup;

// --- Helpers ----------------------------------------------------------------

bool IsCurrentProcessShellHost() {
    HWND shellWnd = GetShellWindow();
    if (shellWnd) {
        DWORD pid = 0;
        GetWindowThreadProcessId(shellWnd, &pid);
        return pid == GetCurrentProcessId();
    }
    // During very early explorer startup, fallback to checking command line.
    PCWSTR cmdLine = GetCommandLineW();
    return !cmdLine || wcsstr(cmdLine, L"/factory") == nullptr;
}

std::wstring ReadStringSetting(PCWSTR name) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring value = raw ? raw : L"";
    Wh_FreeStringSetting(raw);
    return value;
}

bool ParseCoord(std::wstring s, double bound, std::wstring& out) {
    size_t first = s.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos) {
        return false;
    }
    size_t last = s.find_last_not_of(L" \t\r\n");
    s = s.substr(first, last - first + 1);
    if (s.empty() || s.find_first_not_of(L"0123456789.-+") != std::wstring::npos) {
        return false;
    }
    wchar_t* end = nullptr;
    double v = std::wcstod(s.c_str(), &end);
    if (!end || *end != L'\0' || !std::isfinite(v) || std::abs(v) > bound) {
        return false;
    }
    wchar_t buf[32]{};
    swprintf_s(buf, L"%.3f", v);
    out = buf;
    return true;
}

Settings SnapshotSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

void LoadSettings() {
    Settings next;
    // Weather
    next.showWeather = Wh_GetIntSetting(L"showWeather") != 0;
    next.showLocation = Wh_GetIntSetting(L"showLocation") != 0;
    next.locationLabel = ReadStringSetting(L"locationLabel");
    std::wstring lat, lon;
    if (ParseCoord(ReadStringSetting(L"latitude"), 90.0, lat) &&
        ParseCoord(ReadStringSetting(L"longitude"), 180.0, lon)) {
        next.latitude = lat;
        next.longitude = lon;
    }
    next.autoLocation = Wh_GetIntSetting(L"autoLocation") != 0;
    next.imperial = ReadStringSetting(L"units") == L"imperial";
    next.weatherIntervalMinutes =
        std::clamp(Wh_GetIntSetting(L"weatherIntervalMinutes"), 15, 120);
    next.showRainForecast = Wh_GetIntSetting(L"showRainForecast") != 0;
    next.rainForecastHours = std::clamp(Wh_GetIntSetting(L"rainForecastHours"), 4, 8);
    next.timeFormat = ReadStringSetting(L"timeFormat");
    if (next.timeFormat.empty()) next.timeFormat = L"auto";
    next.showFeelsLike = Wh_GetIntSetting(L"showFeelsLike") != 0;
    next.showHighLow = Wh_GetIntSetting(L"showHighLow") != 0;
    next.showHumidity = Wh_GetIntSetting(L"showHumidity") != 0;
    next.showWind = Wh_GetIntSetting(L"showWind") != 0;
    // Media
    next.showMedia = Wh_GetIntSetting(L"showMedia") != 0;
    next.hideMediaWhenIdle = Wh_GetIntSetting(L"hideMediaWhenIdle") != 0;
    next.taskbarControls = ReadStringSetting(L"taskbarControls");
    if (next.taskbarControls.empty()) next.taskbarControls = L"playPauseOnly";
    next.showTaskbarArtwork = Wh_GetIntSetting(L"showTaskbarArtwork") != 0;
    next.showTaskbarSubtitle = Wh_GetIntSetting(L"showTaskbarSubtitle") != 0;
    next.scrollAdjustsVolume = ReadStringSetting(L"mediaScrollAction") == L"volume";
    next.focusOnTitleClick = ReadStringSetting(L"clickTitleAction") == L"focusApp";
    next.showSeekBar = Wh_GetIntSetting(L"showSeekBar") != 0;
    next.showOutputMeter = Wh_GetIntSetting(L"showOutputMeter") != 0;
    next.showShuffleRepeat = Wh_GetIntSetting(L"showShuffleRepeat") != 0;
    next.showPlayerSwitcher = Wh_GetIntSetting(L"showPlayerSwitcher") != 0;
    next.maxTitleWidth =
        static_cast<double>(std::clamp(Wh_GetIntSetting(L"maxTitleWidth"), 80, 360));
    // Appearance & Behavior
    next.pillStyle = ReadStringSetting(L"taskbarButtonStyle") == L"pill";
    next.roundedPopups = ReadStringSetting(L"popupStyle") == L"rounded";
    next.hoverOnlyBackground = Wh_GetIntSetting(L"hoverOnlyBackground") != 0;
    next.mediaFirst = ReadStringSetting(L"widgetOrder") == L"mediaFirst";
    next.leftMargin =
        static_cast<double>(std::clamp(Wh_GetIntSetting(L"leftMargin"), 0, 240));
    next.popupAnimations = Wh_GetIntSetting(L"popupAnimations") != 0;
    next.popupOpenDelayMs = std::clamp(Wh_GetIntSetting(L"popupOpenDelayMs"), 0, 500);
    next.instantPopupSwitch = Wh_GetIntSetting(L"instantPopupSwitch") != 0;
    next.centerMediaPopup = Wh_GetIntSetting(L"centerMediaPopup") != 0;
    // Start Menu & Search
    next.enableStartMotion = Wh_GetIntSetting(L"enableStartMotion") != 0;
    next.showStartRecent = Wh_GetIntSetting(L"showStartRecent") != 0;
    next.compactBarHeight = std::clamp(Wh_GetIntSetting(L"compactBarHeight"), 40, 120);
    next.compactBarRadius = std::clamp(Wh_GetIntSetting(L"compactBarRadius"), 0, 32);
    // OLED
    next.cursorAutoHide = Wh_GetIntSetting(L"cursorAutoHide") != 0;
    next.cursorIdleSeconds = std::clamp(Wh_GetIntSetting(L"cursorIdleSeconds"), 1, 300);
    next.keepTaskbarHiddenOnStart = Wh_GetIntSetting(L"keepTaskbarHiddenOnStart") != 0;

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(next);
}

bool IsReadableMemoryRange(void const* ptr, size_t size) {
    if (!ptr) {
        return false;
    }
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(ptr, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT) {
        return false;
    }
    constexpr DWORD kReadable = PAGE_READONLY | PAGE_READWRITE |
                                PAGE_WRITECOPY | PAGE_EXECUTE_READ |
                                PAGE_EXECUTE_READWRITE |
                                PAGE_EXECUTE_WRITECOPY;
    if (!(mbi.Protect & kReadable) || (mbi.Protect & PAGE_GUARD)) {
        return false;
    }
    auto start = reinterpret_cast<uintptr_t>(ptr);
    auto regionStart = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
    auto regionEnd = regionStart + mbi.RegionSize;
    return start >= regionStart && start <= regionEnd && size <= regionEnd - start;
}

XamlRoot GetTaskbarXamlRoot(HWND taskbarWnd) {
    if (!taskbarWnd || !CTaskBand_ITaskListWndSite_vftable ||
        !CTaskBand_GetTaskbarHost_Original || !TaskbarHost_FrameHeight_Original) {
        return nullptr;
    }

    HWND taskSwWnd = reinterpret_cast<HWND>(GetPropW(taskbarWnd, L"TaskbandHWND"));
    if (!taskSwWnd) {
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(taskSwWnd, 0));
    if (!taskBand) {
        return nullptr;
    }

    void* taskListWndSite = taskBand;
    constexpr int kMaxSlots = 20;
    for (int i = 0;; i++) {
        if (!IsReadableMemoryRange(taskListWndSite, sizeof(void*))) {
            return nullptr;
        }
        if (*reinterpret_cast<void**>(taskListWndSite) == CTaskBand_ITaskListWndSite_vftable) {
            break;
        }
        if (i == kMaxSlots) {
            return nullptr;
        }
        taskListWndSite = reinterpret_cast<void**>(taskListWndSite) + 1;
    }

    void* hostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskListWndSite, hostSharedPtr);
    if (!hostSharedPtr[0]) {
        if (hostSharedPtr[1] && Std_Ref_Decref_Original) {
            Std_Ref_Decref_Original(hostSharedPtr[1]);
        }
        return nullptr;
    }

    size_t elemOffset = 0;
    bool recognized = false;
#if defined(_M_X64) || defined(__x86_64__)
    auto bytes = reinterpret_cast<BYTE const*>(TaskbarHost_FrameHeight_Original);
    if (IsReadableMemoryRange(bytes, 8) && bytes[0] == 0x48 &&
        bytes[1] == 0x83 && bytes[2] == 0xEC && bytes[4] == 0x48 &&
        bytes[5] == 0x83 && bytes[6] == 0xC1 && bytes[7] <= 0x7F) {
        elemOffset = static_cast<size_t>(bytes[7]);
        recognized = true;
    }
#endif

    BYTE* taskbarHost = static_cast<BYTE*>(hostSharedPtr[0]);
    XamlRoot result{nullptr};
    if (recognized && IsReadableMemoryRange(taskbarHost + elemOffset, sizeof(::IUnknown*))) {
        auto elemUnk = *reinterpret_cast<::IUnknown**>(taskbarHost + elemOffset);
        if (elemUnk) {
            FrameworkElement elem{nullptr};
            if (SUCCEEDED(elemUnk->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                                  winrt::put_abi(elem))) &&
                elem) {
                result = elem.XamlRoot();
            }
        }
    }

    if (hostSharedPtr[1] && Std_Ref_Decref_Original) {
        Std_Ref_Decref_Original(hostSharedPtr[1]);
    }
    return result;
}

FrameworkElement FindChildByClassName(FrameworkElement const& root,
                                      std::wstring_view className,
                                      int depth = 24) {
    if (!root || depth <= 0) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        if (!child) {
            continue;
        }
        if (winrt::get_class_name(child) == className) {
            return child;
        }
        if (auto found = FindChildByClassName(child, className, depth - 1)) {
            return found;
        }
    }
    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement const& root,
                                 std::wstring_view name,
                                 int depth = 16) {
    if (!root || depth <= 0) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        if (!child) {
            continue;
        }
        if (child.Name() == name) {
            return child;
        }
        if (auto found = FindChildByName(child, name, depth - 1)) {
            return found;
        }
    }
    return nullptr;
}

// --- Weather Formatting & WinHTTP -------------------------------------------

wchar_t const* WeatherGlyph(int code, bool isDay) {
    if (code == 0 || code == 1) {
        return isDay ? L"\uE706" : L"\uE708";  // Sunny / QuietHours (Moon)
    }
    if (code == 2) {
        return isDay ? L"\uE9C0" : L"\uE708";  // Partly cloudy
    }
    if (code == 3 || code == 45 || code == 48) {
        return L"\uE753";  // Cloud
    }
    if (code >= 95) {
        return L"\uE945";  // Lightning
    }
    if ((code >= 71 && code <= 77) || code == 85 || code == 86) {
        return L"\uE9CA";  // Snow
    }
    if (code >= 51) {
        return L"\uE9C4";  // Rain
    }
    return L"\uE753";
}

wchar_t const* WeatherLabel(int code) {
    switch (code) {
        case 0: return L"Clear";
        case 1: return L"Mostly clear";
        case 2: return L"Partly cloudy";
        case 3: return L"Cloudy";
        case 45:
        case 48: return L"Fog";
        case 51:
        case 53:
        case 55:
        case 56:
        case 57: return L"Drizzle";
        case 61:
        case 63:
        case 65:
        case 66:
        case 67: return L"Rain";
        case 71:
        case 73:
        case 75:
        case 77: return L"Snow";
        case 80:
        case 81:
        case 82: return L"Showers";
        case 85:
        case 86: return L"Snow showers";
        case 95:
        case 96:
        case 99: return L"Storm";
        default: return L"Weather";
    }
}

bool JsonNumber(std::string const& s, char const* key, double& out) {
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = s.find(needle);
    if (pos == std::string::npos) {
        return false;
    }
    pos = s.find(':', pos + needle.size());
    if (pos == std::string::npos) {
        return false;
    }
    pos = s.find_first_not_of(" \t\r\n\"", pos + 1);
    if (pos == std::string::npos) {
        return false;
    }
    char const* begin = s.c_str() + pos;
    char* end = nullptr;
    double val = std::strtod(begin, &end);
    if (end == begin || !std::isfinite(val)) {
        return false;
    }
    out = val;
    return true;
}

bool JsonString(std::string const& s, char const* key, std::string& out) {
    out.clear();
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = s.find(needle);
    if (pos == std::string::npos) {
        return false;
    }
    pos = s.find(':', pos + needle.size());
    if (pos == std::string::npos) {
        return false;
    }
    pos = s.find_first_not_of(" \t\r\n", pos + 1);
    if (pos == std::string::npos || s[pos] != '"') {
        return false;
    }
    pos++;
    while (pos < s.size()) {
        char c = s[pos++];
        if (c == '\\' && pos < s.size()) {
            out.push_back(s[pos++]);
            continue;
        }
        if (c == '"') {
            return true;
        }
        out.push_back(c);
    }
    return false;
}

std::wstring Utf8ToWide(std::string const& utf8) {
    if (utf8.empty()) {
        return {};
    }
    int len = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(),
                                  static_cast<int>(utf8.size()), nullptr, 0);
    if (len <= 0) {
        return {};
    }
    std::wstring wide(static_cast<size_t>(len), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), static_cast<int>(utf8.size()),
                        wide.data(), len);
    return wide;
}

std::wstring AbbreviateUsState(std::wstring const& region) {
    struct StateEntry { wchar_t const* name; wchar_t const* code; };
    static constexpr StateEntry kStates[] = {
        {L"Alabama", L"AL"}, {L"Alaska", L"AK"}, {L"Arizona", L"AZ"},
        {L"Arkansas", L"AR"}, {L"California", L"CA"}, {L"Colorado", L"CO"},
        {L"Connecticut", L"CT"}, {L"Delaware", L"DE"}, {L"District of Columbia", L"DC"},
        {L"Florida", L"FL"}, {L"Georgia", L"GA"}, {L"Hawaii", L"HI"},
        {L"Idaho", L"ID"}, {L"Illinois", L"IL"}, {L"Indiana", L"IN"},
        {L"Iowa", L"IA"}, {L"Kansas", L"KS"}, {L"Kentucky", L"KY"},
        {L"Louisiana", L"LA"}, {L"Maine", L"ME"}, {L"Maryland", L"MD"},
        {L"Massachusetts", L"MA"}, {L"Michigan", L"MI"}, {L"Minnesota", L"MN"},
        {L"Mississippi", L"MS"}, {L"Missouri", L"MO"}, {L"Montana", L"MT"},
        {L"Nebraska", L"NE"}, {L"Nevada", L"NV"}, {L"New Hampshire", L"NH"},
        {L"New Jersey", L"NJ"}, {L"New Mexico", L"NM"}, {L"New York", L"NY"},
        {L"North Carolina", L"NC"}, {L"North Dakota", L"ND"}, {L"Ohio", L"OH"},
        {L"Oklahoma", L"OK"}, {L"Oregon", L"OR"}, {L"Pennsylvania", L"PA"},
        {L"Rhode Island", L"RI"}, {L"South Carolina", L"SC"}, {L"South Dakota", L"SD"},
        {L"Tennessee", L"TN"}, {L"Texas", L"TX"}, {L"Utah", L"UT"},
        {L"Vermont", L"VT"}, {L"Virginia", L"VA"}, {L"Washington", L"WA"},
        {L"West Virginia", L"WV"}, {L"Wisconsin", L"WI"}, {L"Wyoming", L"WY"},
    };
    for (auto const& s : kStates) {
        if (_wcsicmp(region.c_str(), s.name) == 0) {
            return s.code;
        }
    }
    return region;
}

bool HttpGetHttps(wchar_t const* host, std::wstring const& path, std::string& body) {
    body.clear();
    HINTERNET session = WinHttpOpen(L"WindhawkOledShell/1.0",
                                    WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                    nullptr, nullptr, 0);
    if (!session) {
        return false;
    }
    WinHttpSetTimeouts(session, 5000, 5000, 5000, 5000);

    HINTERNET conn = WinHttpConnect(session, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
    HINTERNET req = conn ? WinHttpOpenRequest(conn, L"GET", path.c_str(), nullptr,
                                              WINHTTP_NO_REFERER,
                                              WINHTTP_DEFAULT_ACCEPT_TYPES,
                                              WINHTTP_FLAG_SECURE)
                         : nullptr;
    bool ok = req &&
              WinHttpSendRequest(req, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                                 WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
              WinHttpReceiveResponse(req, nullptr);

    DWORD status = 0;
    DWORD statusSize = sizeof(status);
    if (ok) {
        ok = WinHttpQueryHeaders(req,
                                 WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                 nullptr, &status, &statusSize, nullptr) &&
             status == 200;
    }

    while (ok) {
        if (g_unloading.load() ||
            (g_stopEvent && WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0)) {
            ok = false;
            break;
        }
        DWORD avail = 0;
        if (!WinHttpQueryDataAvailable(req, &avail)) {
            ok = false;
            break;
        }
        if (avail == 0) {
            break;
        }
        if (body.size() + avail > 65536) {
            ok = false;
            break;
        }
        size_t oldSize = body.size();
        body.resize(oldSize + avail);
        DWORD read = 0;
        if (!WinHttpReadData(req, body.data() + oldSize, avail, &read)) {
            ok = false;
            break;
        }
        body.resize(oldSize + read);
    }

    if (req) WinHttpCloseHandle(req);
    if (conn) WinHttpCloseHandle(conn);
    WinHttpCloseHandle(session);
    return ok && !body.empty();
}

bool ResolveCoordinates(Settings const& cfg,
                        std::wstring& lat,
                        std::wstring& lon,
                        std::wstring& locLabel) {
    locLabel = cfg.locationLabel;

    if (!cfg.latitude.empty() && !cfg.longitude.empty()) {
        lat = cfg.latitude;
        lon = cfg.longitude;
        return true;
    }
    if (!cfg.autoLocation) {
        return false;
    }

    // Check cached coordinates + location label first (avoids geo IP requests).
    wchar_t cached[128]{};
    wchar_t cachedLoc[128]{};
    bool hasCoords = false;
    bool hasLoc = Wh_GetStringValue(kCacheLocationKey, cachedLoc, ARRAYSIZE(cachedLoc)) != 0 &&
                  cachedLoc[0] != L'\0';
    if (Wh_GetStringValue(kCacheCoordsKey, cached, ARRAYSIZE(cached))) {
        std::wstring s(cached);
        size_t space = s.find(L' ');
        if (space != std::wstring::npos &&
            ParseCoord(s.substr(0, space), 90.0, lat) &&
            ParseCoord(s.substr(space + 1), 180.0, lon)) {
            hasCoords = true;
        }
    }
    if (hasLoc && locLabel.empty()) {
        locLabel = cachedLoc;
    }
    if (hasCoords && (hasLoc || !cfg.showLocation || !cfg.locationLabel.empty())) {
        return true;
    }

    std::string body;
    if (!HttpGetHttps(L"get.geojs.io", L"/v1/ip/geo.json", body)) {
        return hasCoords;
    }
    double dLat = 0.0, dLon = 0.0;
    if (JsonNumber(body, "latitude", dLat) && JsonNumber(body, "longitude", dLon)) {
        wchar_t latBuf[32]{}, lonBuf[32]{}, cacheBuf[80]{};
        swprintf_s(latBuf, L"%.3f", dLat);
        swprintf_s(lonBuf, L"%.3f", dLon);
        lat = latBuf;
        lon = lonBuf;
        swprintf_s(cacheBuf, L"%s %s", lat.c_str(), lon.c_str());
        Wh_SetStringValue(kCacheCoordsKey, cacheBuf);
        hasCoords = true;
    }

    std::string cityUtf8, regionUtf8, countryUtf8;
    JsonString(body, "city", cityUtf8);
    JsonString(body, "region", regionUtf8);
    JsonString(body, "country_code", countryUtf8);
    std::wstring city = Utf8ToWide(cityUtf8);
    std::wstring region = Utf8ToWide(regionUtf8);
    if (!region.empty() && _stricmp(countryUtf8.c_str(), "US") == 0) {
        region = AbbreviateUsState(region);
    }
    std::wstring formatted;
    if (!city.empty() && !region.empty()) {
        formatted = city + L", " + region;
    } else if (!city.empty()) {
        formatted = city;
    } else if (!region.empty()) {
        formatted = region;
    }
    if (!formatted.empty()) {
        Wh_SetStringValue(kCacheLocationKey, formatted.c_str());
        if (locLabel.empty()) {
            locLabel = formatted;
        }
    }
    return hasCoords;
}

WeatherSnapshot FetchWeather(Settings const& cfg) {
    WeatherSnapshot snap;
    snap.imperial = cfg.imperial;

    std::wstring lat, lon, locLabel;
    if (!ResolveCoordinates(cfg, lat, lon, locLabel)) {
        snap.failed = true;
        snap.tooltip = L"Set latitude/longitude in Windhawk settings";
        return snap;
    }
    snap.location = locLabel;

    std::wstring path =
        L"/v1/forecast?latitude=" + lat +
        L"&longitude=" + lon +
        L"&current=temperature_2m,apparent_temperature,relative_humidity_2m,weather_code,is_day,wind_speed_10m"
        L"&hourly=precipitation_probability"
        L"&daily=temperature_2m_max,temperature_2m_min,precipitation_probability_max&forecast_days=2"
        L"&timezone=auto";
    if (cfg.imperial) {
        path += L"&temperature_unit=fahrenheit&wind_speed_unit=mph";
    }

    std::string body;
    if (!HttpGetHttps(L"api.open-meteo.com", path, body)) {
        snap.failed = true;
        snap.tooltip = L"Weather update failed";
        return snap;
    }

    size_t currentPos = body.find("\"current\":");
    if (currentPos == std::string::npos) {
        snap.failed = true;
        snap.tooltip = L"Unexpected weather response";
        return snap;
    }
    std::string current = body.substr(currentPos);

    double temp = 0.0, code = 0.0, isDay = 1.0, feels = 0.0, hum = 0.0, wind = 0.0;
    if (!JsonNumber(current, "temperature_2m", temp) ||
        !JsonNumber(current, "weather_code", code)) {
        snap.failed = true;
        snap.tooltip = L"Incomplete weather response";
        return snap;
    }
    JsonNumber(current, "is_day", isDay);
    bool hasFeels = JsonNumber(current, "apparent_temperature", feels);
    bool hasHum = JsonNumber(current, "relative_humidity_2m", hum);
    bool hasWind = JsonNumber(current, "wind_speed_10m", wind);

    snap.valid = true;
    snap.temp = temp;
    snap.code = static_cast<int>(code);
    snap.isDay = isDay != 0.0;
    snap.feelsLike = feels;
    snap.humidity = hum;
    snap.windSpeed = wind;
    snap.hasFeels = hasFeels;
    snap.hasHumidity = hasHum;
    snap.hasWind = hasWind;

    size_t dailyPos = body.find("\"daily\":");
    if (dailyPos != std::string::npos) {
        std::string daily = body.substr(dailyPos);
        double hi = 0.0, lo = 0.0;
        // Daily arrays contain [value], skip '[' in a tiny helper scan.
        auto jsonFirstArrayNum = [](std::string const& s, char const* key, double& out) {
            std::string needle = std::string("\"") + key + "\"";
            size_t p = s.find(needle);
            if (p == std::string::npos) return false;
            p = s.find('[', p + needle.size());
            if (p == std::string::npos) return false;
            p = s.find_first_not_of(" \t\r\n", p + 1);
            if (p == std::string::npos) return false;
            char const* begin = s.c_str() + p;
            char* end = nullptr;
            double val = std::strtod(begin, &end);
            if (end == begin || !std::isfinite(val)) return false;
            out = val;
            return true;
        };
        if (jsonFirstArrayNum(daily, "temperature_2m_max", hi) &&
            jsonFirstArrayNum(daily, "temperature_2m_min", lo)) {
            snap.hasDaily = true;
            snap.tempMax = hi;
            snap.tempMin = lo;
        }
        double rainMax = 0.0;
        if (jsonFirstArrayNum(daily, "precipitation_probability_max", rainMax)) {
            snap.rainChanceMax = std::clamp(static_cast<int>(std::lround(rainMax)), 0, 100);
        }
    }

    // Parse the next 6 hourly precipitation probabilities starting at current.time's hour.
    std::string curTime;
    size_t curTimeEnd = body.find("\"hourly\":");
    std::string curSection = curTimeEnd != std::string::npos
                                 ? body.substr(currentPos, curTimeEnd - currentPos)
                                 : current;
    JsonString(curSection, "time", curTime);
    size_t hourlyPos = body.find("\"hourly\":");
    if (hourlyPos != std::string::npos && curTime.size() >= 13) {
        std::string hourPrefix = curTime.substr(0, 13); // "YYYY-MM-DDTHH"
        std::string hourly = body.substr(hourlyPos);
        size_t timesKey = hourly.find("\"time\"");
        size_t probKey = hourly.find("\"precipitation_probability\"");
        if (timesKey != std::string::npos && probKey != std::string::npos) {
            size_t tArr = hourly.find('[', timesKey);
            size_t pArr = hourly.find('[', probKey);
            size_t tEnd = tArr != std::string::npos ? hourly.find(']', tArr) : std::string::npos;
            size_t pEnd = pArr != std::string::npos ? hourly.find(']', pArr) : std::string::npos;
            if (tArr != std::string::npos && tEnd != std::string::npos &&
                pArr != std::string::npos && pEnd != std::string::npos) {
                std::vector<std::string> times;
                size_t scan = tArr + 1;
                while (scan < tEnd) {
                    size_t q1 = hourly.find('"', scan);
                    if (q1 == std::string::npos || q1 >= tEnd) break;
                    size_t q2 = hourly.find('"', q1 + 1);
                    if (q2 == std::string::npos || q2 >= tEnd) break;
                    times.push_back(hourly.substr(q1 + 1, q2 - q1 - 1));
                    scan = q2 + 1;
                }
                std::vector<int> probs;
                scan = pArr + 1;
                while (scan < pEnd) {
                    scan = hourly.find_first_of("0123456789-", scan);
                    if (scan == std::string::npos || scan >= pEnd) break;
                    char const* begin = hourly.c_str() + scan;
                    char* end = nullptr;
                    long v = std::strtol(begin, &end, 10);
                    if (end == begin) break;
                    probs.push_back(std::clamp(static_cast<int>(v), 0, 100));
                    scan = static_cast<size_t>(end - hourly.c_str());
                }
                size_t startIdx = 0;
                bool found = false;
                for (size_t i = 0; i < times.size(); ++i) {
                    if (times[i].size() >= 13 && times[i].compare(0, 13, hourPrefix) == 0) {
                        startIdx = i;
                        found = true;
                        break;
                    }
                }
                if (found) {
                    bool use24h = false;
                    if (cfg.timeFormat == L"24h") {
                        use24h = true;
                    } else if (cfg.timeFormat == L"12h") {
                        use24h = false;
                    } else {
                        wchar_t itime[8]{};
                        if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_ITIME, itime, ARRAYSIZE(itime))) {
                            use24h = (itime[0] == L'1');
                        }
                    }
                    for (size_t k = 0; k < 8 && (startIdx + k) < times.size() && (startIdx + k) < probs.size(); ++k) {
                        HourRain entry;
                        entry.chance = probs[startIdx + k];
                        if (k == 0) {
                            entry.label = L"Now";
                        } else if (times[startIdx + k].size() >= 13) {
                            int hh = std::atoi(times[startIdx + k].c_str() + 11);
                            if (use24h) {
                                wchar_t buf[16]{};
                                swprintf_s(buf, L"%02d:00", hh);
                                entry.label = buf;
                            } else {
                                int h12 = hh % 12;
                                if (h12 == 0) h12 = 12;
                                entry.label = std::to_wstring(h12) + (hh < 12 ? L"AM" : L"PM");
                            }
                        }
                        snap.rainHours.push_back(std::move(entry));
                    }
                    snap.hasRain = !snap.rainHours.empty();
                }
            }
        }
    }

    wchar_t tip[224]{};
    wchar_t const* unit = cfg.imperial ? L"\u00B0F" : L"\u00B0C";
    std::wstring suffix = locLabel.empty() ? L"" : (L" \u2022 " + locLabel);
    if (hasFeels) {
        swprintf_s(tip, L"%s \u2022 Feels like %d%s%s",
                   WeatherLabel(snap.code),
                   static_cast<int>(std::lround(feels)), unit,
                   suffix.c_str());
    } else {
        swprintf_s(tip, L"%s%s", WeatherLabel(snap.code), suffix.c_str());
    }
    snap.tooltip = tip;
    return snap;
}

// --- UI Update & Widget Creation (UI Thread Only) ---------------------------

SolidColorBrush MakeBrush(BYTE a, BYTE r, BYTE g, BYTE b) {
    return SolidColorBrush(ColorHelper::FromArgb(a, r, g, b));
}

Brush LookupThemeBrush(PCWSTR key, Color fallback) {
    try {
        if (auto app = Application::Current()) {
            if (auto res = app.Resources().TryLookup(winrt::box_value(key))) {
                if (auto brush = res.try_as<Brush>()) return brush;
            }
        }
    } catch (...) {
    }
    return SolidColorBrush(fallback);
}

// Official WinUI 3 Dark tokens (Common_themeresources_any.xaml):
// ControlCornerRadius = 4, SubtleFillColorSecondary = #0FFFFFFF,
// ControlStrokeColorDefault = #12FFFFFF.
Border MakeWindowsTaskbarHoverLayer() {
    Border bg;
    bg.CornerRadius(CornerRadius{4, 4, 4, 4});
    bg.Background(LookupThemeBrush(
        L"SubtleFillColorSecondaryBrush", ColorHelper::FromArgb(0x0F, 0xFF, 0xFF, 0xFF)));
    bg.BorderBrush(LookupThemeBrush(
        L"ControlStrokeColorDefaultBrush", ColorHelper::FromArgb(0x12, 0xFF, 0xFF, 0xFF)));
    bg.BorderThickness(Thickness{1, 1, 1, 1});
    bg.Opacity(0.0);
    bg.IsHitTestVisible(false);
    return bg;
}

TextBlock WidgetText(PCWSTR value, double size, bool emphasis = false) {
    TextBlock text;
    text.FontFamily(FontFamily(L"Segoe UI Variable Text, Segoe UI"));
    text.FontSize(size);
    text.Text(value);
    text.VerticalAlignment(VerticalAlignment::Center);
    text.TextTrimming(TextTrimming::CharacterEllipsis);
    text.Foreground(MakeBrush(emphasis ? 0xFA : 0xC0, 0xF2, 0xF2, 0xF7));
    if (emphasis) {
        text.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    }
    return text;
}

Border WeatherTile(PCWSTR label, PCWSTR path, TextBlock& value) {
    // Only static icon geometry goes through XAML. Forecast text stays plain.
    std::wstring markup =
        LR"(<Path xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" )"
        LR"(Width="20" Height="20" Stroke="#C0F2F2F7" StrokeThickness="1.4" )"
        LR"(StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round" Data=")";
    markup += path;
    markup += L"\"/>";
    auto icon = Markup::XamlReader::Load(markup).as<FrameworkElement>();
    icon.VerticalAlignment(VerticalAlignment::Center);
    StackPanel column;
    column.Children().Append(WidgetText(label, 12));
    value = WidgetText(L"\u2014", 15, true);
    column.Children().Append(value);
    StackPanel row;
    row.Orientation(Orientation::Horizontal);
    row.Spacing(9);
    row.Children().Append(icon);
    row.Children().Append(column);
    Border tile;
    tile.Width(142);
    tile.Background(LookupThemeBrush(
        L"CardBackgroundFillColorDefaultBrush", ColorHelper::FromArgb(0x0D, 0xFF, 0xFF, 0xFF)));
    tile.Padding(Thickness{12, 9, 12, 9});
    tile.CornerRadius(CornerRadius{4, 4, 4, 4});
    tile.Child(row);
    return tile;
}

StackPanel BuildWeatherCard(WeatherCard& card) {
    StackPanel content;
    content.Width(292);
    content.Spacing(12);
    StackPanel heading;
    heading.Orientation(Orientation::Horizontal);
    heading.Spacing(10);
    card.glyph = WidgetText(L"\uE753", 32, true);
    card.glyph.FontFamily(FontFamily(L"Segoe Fluent Icons, Segoe MDL2 Assets"));
    card.temperature = WidgetText(L"\u2014", 34, true);
    card.condition = WidgetText(L"Weather", 15, true);
    card.location = WidgetText(L"Loading\u2026", 12.5);
    StackPanel summary;
    summary.VerticalAlignment(VerticalAlignment::Center);
    summary.Children().Append(card.condition);
    summary.Children().Append(card.location);
    heading.Children().Append(card.glyph);
    heading.Children().Append(card.temperature);
    heading.Children().Append(summary);
    content.Children().Append(heading);

    StackPanel tiles;
    tiles.Spacing(8);
    card.feelsTile = WeatherTile(L"Feels like", L"M8 11 V4 A2 2 0 0 1 12 4 V11 A4 4 0 1 1 8 11 Z M10 8 V15", card.feels);
    card.rangeTile = WeatherTile(L"High / Low", L"M2 7 L6 3 L10 7 M6 3 V15 M10 13 L14 17 L18 13 M14 17 V5", card.range);
    card.humidityTile = WeatherTile(L"Humidity", L"M10 2 C8 5 4 9 4 12 A6 6 0 0 0 16 12 C16 9 12 5 10 2 Z M7 12 Q7 14 9 15", card.humidity);
    card.windTile = WeatherTile(L"Wind", L"M2 7 H10 A2.5 2.5 0 1 0 7.5 4.5 M2 10 H16 A2 2 0 1 0 14 8 M3 13 H11 A2.5 2.5 0 1 1 8.5 15.5", card.wind);
    card.row1 = StackPanel();
    card.row1.Orientation(Orientation::Horizontal);
    card.row1.Spacing(8);
    card.row1.Children().Append(card.feelsTile);
    card.row1.Children().Append(card.rangeTile);
    card.row2 = StackPanel();
    card.row2.Orientation(Orientation::Horizontal);
    card.row2.Spacing(8);
    card.row2.Children().Append(card.humidityTile);
    card.row2.Children().Append(card.windTile);
    tiles.Children().Append(card.row1);
    tiles.Children().Append(card.row2);
    card.tilesPanel = tiles;
    content.Children().Append(tiles);

    // Compact hourly rain probability strip (supports 4 to 8 hours live).
    Border rainCard;
    rainCard.Width(292);
    rainCard.Background(LookupThemeBrush(
        L"CardBackgroundFillColorDefaultBrush", ColorHelper::FromArgb(0x0D, 0xFF, 0xFF, 0xFF)));
    rainCard.Padding(Thickness{12, 9, 12, 9});
    rainCard.CornerRadius(CornerRadius{4, 4, 4, 4});
    rainCard.Visibility(Visibility::Collapsed);
    StackPanel rainStack;
    rainStack.Spacing(8);
    Grid rainHeader;
    StackPanel rainTitleRow;
    rainTitleRow.Orientation(Orientation::Horizontal);
    rainTitleRow.Spacing(7);
    auto rainIcon = Markup::XamlReader::Load(
        LR"(<Path xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" )"
        LR"(Width="16" Height="16" Stroke="#C0F2F2F7" StrokeThickness="1.35" )"
        LR"(StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round" )"
        LR"(Data="M3 9 A5 5 0 0 1 13 9 Z M8 9 V13 A1.5 1.5 0 0 1 5 13"/>)").as<FrameworkElement>();
    rainIcon.VerticalAlignment(VerticalAlignment::Center);
    rainTitleRow.Children().Append(rainIcon);
    rainTitleRow.Children().Append(WidgetText(L"Rain forecast", 12, true));
    rainHeader.Children().Append(rainTitleRow);
    card.rainSummary = WidgetText(L"\u2014", 11.5);
    card.rainSummary.HorizontalAlignment(HorizontalAlignment::Right);
    rainHeader.Children().Append(card.rainSummary);
    rainStack.Children().Append(rainHeader);

    Grid barsGrid;
    for (int i = 0; i < 8; ++i) {
        ColumnDefinition col;
        col.Width(GridLength{i < 6 ? 1.0 : 0.0, i < 6 ? GridUnitType::Star : GridUnitType::Pixel});
        barsGrid.ColumnDefinitions().Append(col);

        StackPanel slot;
        slot.HorizontalAlignment(HorizontalAlignment::Center);
        slot.Spacing(3);
        slot.Visibility(i < 6 ? Visibility::Visible : Visibility::Collapsed);
        Border track;
        track.Width(8);
        track.Height(24);
        track.CornerRadius(CornerRadius{4, 4, 4, 4});
        track.Background(MakeBrush(0x18, 255, 255, 255));
        Border fill;
        fill.Width(8);
        fill.Height(2);
        fill.CornerRadius(CornerRadius{4, 4, 4, 4});
        fill.VerticalAlignment(VerticalAlignment::Bottom);
        fill.Background(MakeBrush(0xD0, 106, 207, 255));
        track.Child(fill);
        slot.Children().Append(track);

        auto pct = WidgetText(L"0%", 10.5, true);
        pct.HorizontalAlignment(HorizontalAlignment::Center);
        auto hr = WidgetText(L"\u2014", 10);
        hr.HorizontalAlignment(HorizontalAlignment::Center);
        slot.Children().Append(pct);
        slot.Children().Append(hr);
        Grid::SetColumn(slot, i);
        barsGrid.Children().Append(slot);
        card.rainBars[i] = {slot, col, fill, pct, hr};
    }
    rainStack.Children().Append(barsGrid);
    rainCard.Child(rainStack);
    card.rainCard = rainCard;
    content.Children().Append(rainCard);
    return content;
}

std::wstring TimeLabel(double seconds) {
    int total = static_cast<int>(std::max(0.0, seconds));
    wchar_t label[32]{};
    if (total >= 3600) swprintf_s(label, L"%d:%02d:%02d", total / 3600, total / 60 % 60, total % 60);
    else swprintf_s(label, L"%d:%02d", total / 60, total % 60);
    return label;
}

void UpdateTimeline() {
    auto& ui = g_popup;
    if (!ui.slider || !g_timelineVisible.load()) return;
    MediaSnapshot media;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        media = g_mediaSnapshot;
    }
    double duration = media.end - media.start;
    bool showSeek = SnapshotSettings().showSeekBar && duration > 0;
    ui.timeline.Visibility(showSeek ? Visibility::Visible : Visibility::Collapsed);
    if (!showSeek || ui.track != media.track) {
        ui.changedAt = 0;
        return;
    }
    if (ui.changedAt) {
        // Coalesce drag events. Send one command after release, never on a
        // programmatic refresh or after the source has changed.
        if (GetTickCount64() - ui.changedAt < 120 || (GetAsyncKeyState(VK_LBUTTON) & 0x8000)) return;
        ui.changedAt = 0;
        double targetPos = std::clamp(media.start + ui.slider.Value(), media.start, media.end);
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            g_pendingSeek = {ui.track, targetPos};
            g_seekHoldTrack = ui.track;
            g_seekHoldPos = targetPos;
            g_seekHoldUntil = GetTickCount64() + 1500;
            g_mediaSnapshot.position = targetPos;
            g_mediaSnapshot.updated = winrt::clock::now();
        }
        ui.elapsed.Text(TimeLabel(targetPos - media.start));
        SetEvent(g_commandEvent);
        return;
    }
    double elapsed = media.position - media.start;
    if (media.rate && media.updated.time_since_epoch().count() > 0) {
        elapsed += media.rate * std::max(0.0, std::chrono::duration<double>(
            winrt::clock::now() - media.updated).count());
    }
    elapsed = std::clamp(elapsed, 0.0, duration);
    ui.updating = true;
    double inset = duration >= 3600 ? 60 : 41;
    ui.slider.Margin(Thickness{inset, 0, inset, 0});
    ui.slider.Maximum(duration);
    ui.slider.Value(elapsed);
    ui.updating = false;
    ui.elapsed.Text(TimeLabel(elapsed));
    ui.duration.Text(TimeLabel(duration));
}

std::wstring PlayerName(std::wstring id) {
    auto bang = id.find(L'!');
    if (bang != std::wstring::npos) id.resize(bang);
    auto package = id.find(L'_');
    if (package != std::wstring::npos && bang != std::wstring::npos) id.resize(package);
    if (id == L"Microsoft.ZuneMusic") return L"Media Player";
    if (id == L"MSEdge") return L"Microsoft Edge";
    if (id == L"Chrome") return L"Google Chrome";
    if (id == L"SpotifyAB.SpotifyMusic") return L"Spotify";
    if (id == L"AppleInc.AppleMusicWin") return L"Apple Music";
    if (id.ends_with(L".exe")) id.resize(id.size() - 4);
    if (auto pos = id.find_last_of(L"\\."); pos != std::wstring::npos) id.erase(0, pos + 1);
    return id.empty() ? L"Media" : id;
}

constexpr float kPlayerWidth = 360;

void DrawOutputLevel() {
    if (!SnapshotSettings().showOutputMeter) return;
    auto& ui = g_popup;
    auto& levels = ui.levels;
    if (ui.playing) {
        SetEvent(g_levelEvent);
        std::move(levels.begin() + 1, levels.end(), levels.begin());
        levels.back() = std::sqrt(g_outputPeak.load());
    }
    PointCollection line, fill;
    for (size_t i = 0; i < levels.size(); ++i) {
        float x = i * kPlayerWidth / (levels.size() - 1);
        winrt::Windows::Foundation::Point point{x, 16 - 14 * levels[i]};
        line.Append(point);
        fill.Append(point);
    }
    for (size_t i = levels.size(); i-- > 0;) {
        fill.Append({i * kPlayerWidth / (levels.size() - 1), 18 + 10 * levels[i]});
    }
    ui.line.Points(line);
    ui.fill.Points(fill);
}

void UpdateModeButton(Button const& button, bool enabled, bool active, PCWSTR label) {
    button.IsEnabled(enabled);
    auto icon = button.Content().as<FontIcon>();
    icon.Foreground(active ? MakeBrush(255, 126, 210, 255)
                           : MakeBrush(0xE6, 237, 237, 239));
    icon.Opacity(enabled ? 1.0 : 0.45);
    Automation::AutomationProperties::SetName(button, label);
}

void UpdatePlayerSwitcher(std::vector<SessionEntry> const& sessions);

void ApplyLiveAppearance(Settings const& cfg) {
    // Taskbar widget order
    if (g_rootWidget && g_weatherButton && g_mediaBorder && g_lastMediaFirst != cfg.mediaFirst) {
        g_rootWidget.Children().Clear();
        if (cfg.mediaFirst) {
            g_rootWidget.Children().Append(g_mediaBorder);
            g_rootWidget.Children().Append(g_weatherButton);
        } else {
            g_rootWidget.Children().Append(g_weatherButton);
            g_rootWidget.Children().Append(g_mediaBorder);
        }
        g_lastMediaFirst = cfg.mediaFirst;
    }

    // Taskbar button style (Windows 11 4px/40px vs Rounded pill 16px/32px)
    double btnH = cfg.pillStyle ? 32.0 : 40.0;
    double btnR = cfg.pillStyle ? 16.0 : 4.0;
    CornerRadius btnCorner{btnR, btnR, btnR, btnR};
    double artSize = cfg.pillStyle ? 22.0 : 24.0;
    double artR = cfg.pillStyle ? 11.0 : 4.0;
    CornerRadius artCorner{artR, artR, artR, artR};
    if (g_weatherButton && g_weatherHost && g_weatherHoverBg && g_weatherContent) {
        g_weatherButton.MinHeight(btnH);
        g_weatherButton.CornerRadius(btnCorner);
        g_weatherHost.MinHeight(btnH);
        g_weatherHoverBg.CornerRadius(btnCorner);
        g_weatherHoverBg.BorderThickness(Thickness{cfg.pillStyle ? 0.0 : 1.0,
                                                   cfg.pillStyle ? 0.0 : 1.0,
                                                   cfg.pillStyle ? 0.0 : 1.0,
                                                   cfg.pillStyle ? 0.0 : 1.0});
        g_weatherContent.Margin(cfg.pillStyle ? Thickness{13, 4, 13, 4}
                                              : Thickness{10, 0, 10, 0});
    }
    if (g_mediaBorder && g_mediaHost && g_mediaHoverBg && g_mediaContent) {
        g_mediaBorder.MinHeight(btnH);
        g_mediaBorder.CornerRadius(btnCorner);
        g_mediaHost.MinHeight(btnH);
        g_mediaHoverBg.CornerRadius(btnCorner);
        g_mediaHoverBg.BorderThickness(Thickness{cfg.pillStyle ? 0.0 : 1.0,
                                                 cfg.pillStyle ? 0.0 : 1.0,
                                                 cfg.pillStyle ? 0.0 : 1.0,
                                                 cfg.pillStyle ? 0.0 : 1.0});
        g_mediaContent.Margin(cfg.pillStyle ? Thickness{5, 0, 6, 0}
                                            : Thickness{8, 0, 8, 0});
    }
    if (g_popup.thumbnail) {
        g_popup.thumbnail.Width(artSize);
        g_popup.thumbnail.Height(artSize);
        g_popup.thumbnail.CornerRadius(artCorner);
    }

    // Hover-only vs subtle always-on widget background
    if (g_weatherHover.hoverBg && (!g_weatherHover.flyout || !g_weatherHover.flyout.IsOpen())) {
        g_weatherHover.AnimateHover(false);
    }
    if (g_mediaHover.hoverBg && (!g_mediaHover.flyout || !g_mediaHover.flyout.IsOpen())) {
        g_mediaHover.AnimateHover(false);
    }

    // Popup style (WinUI 3 8px/4px vs Rounded 16px/11px)
    double shellR = cfg.roundedPopups ? 16.0 : 8.0;
    double innerR = cfg.roundedPopups ? 11.0 : 4.0;
    double smallR = cfg.roundedPopups ? 9.0 : 4.0;
    CornerRadius shellCorner{shellR, shellR, shellR, shellR};
    CornerRadius innerCorner{innerR, innerR, innerR, innerR};
    CornerRadius smallCorner{smallR, smallR, smallR, smallR};
    if (g_weatherHover.shell) g_weatherHover.shell.CornerRadius(shellCorner);
    if (g_mediaHover.shell) g_mediaHover.shell.CornerRadius(shellCorner);
    if (g_card.feelsTile) g_card.feelsTile.CornerRadius(innerCorner);
    if (g_card.rangeTile) g_card.rangeTile.CornerRadius(innerCorner);
    if (g_card.humidityTile) g_card.humidityTile.CornerRadius(innerCorner);
    if (g_card.windTile) g_card.windTile.CornerRadius(innerCorner);
    if (g_card.rainCard) g_card.rainCard.CornerRadius(innerCorner);
    if (g_mediaBadge) g_mediaBadge.CornerRadius(smallCorner);
    if (g_popup.cover) {
        double coverR = cfg.roundedPopups ? 13.0 : 8.0;
        g_popup.cover.CornerRadius(CornerRadius{coverR, coverR, coverR, coverR});
    }
    for (auto const& btn : {g_popup.shuffle, g_popup.prev, g_popup.next, g_popup.repeat}) {
        if (btn) btn.CornerRadius(smallCorner);
    }
    g_mediaHover.shell.RenderTransformOrigin(
        Point{cfg.centerMediaPopup ? 0.5f : 0.25f, 1.0f});
}

void ApplySnapshotsToUi() {
    if (g_unloading.load() || !g_rootWidget) {
        return;
    }

    Settings cfg = SnapshotSettings();
    ApplyLiveAppearance(cfg);
    MediaSnapshot media;
    WeatherSnapshot weather;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        media = g_mediaSnapshot;
        weather = g_weatherSnapshot;
    }

    g_rootWidget.Margin(Thickness{cfg.leftMargin, 0.0, 0.0, 0.0});

    // Weather pill
    if (g_weatherButton) {
        g_weatherButton.Visibility(cfg.showWeather ? Visibility::Visible
                                                   : Visibility::Collapsed);
        if (cfg.showWeather) {
            if (weather.valid) {
                g_weatherGlyph.Text(WeatherGlyph(weather.code, weather.isDay));
                wchar_t tempStr[32]{};
                swprintf_s(tempStr, L"%d%s", static_cast<int>(std::lround(weather.temp)),
                           weather.imperial ? L"\u00B0F" : L"\u00B0C");
                std::wstring label = tempStr;
                std::wstring loc = !cfg.locationLabel.empty() ? cfg.locationLabel
                                                              : weather.location;
                if (cfg.showLocation && !loc.empty()) {
                    label += L" \u2022 " + loc;
                }
                g_weatherText.Text(label);
            } else {
                g_weatherGlyph.Text(L"\uE753");
                g_weatherText.Text(weather.failed ? L"--\u00B0" : L"...\u00B0");
            }
            Automation::AutomationProperties::SetName(g_weatherButton, weather.tooltip);
        } else {
            g_weatherHover.Close();
        }
    }

    if (g_card.temperature) {
        auto number = [](double value) { return std::to_wstring(std::lround(value)); };
        const auto unit = weather.imperial ? L"\u00B0F" : L"\u00B0C";
        const auto& location = cfg.locationLabel.empty() ? weather.location : cfg.locationLabel;
        g_card.glyph.Text(weather.valid ? WeatherGlyph(weather.code, weather.isDay) : L"\uE753");
        g_card.temperature.Text(weather.valid ? number(weather.temp) + unit : L"\u2014");
        g_card.condition.Text(weather.valid ? WeatherLabel(weather.code) : L"Weather");
        g_card.location.Text(weather.valid ? location :
                             weather.failed ? L"Reopen to retry" : L"Loading\u2026");
        g_card.location.Visibility(!weather.valid || (cfg.showLocation && !location.empty())
                                       ? Visibility::Visible : Visibility::Collapsed);
        g_card.location.MaxWidth(weather.imperial ? 126 : 142);
        g_card.feels.Text(weather.hasFeels ? number(weather.feelsLike) + unit : L"\u2014");
        g_card.range.Text(weather.hasDaily ? number(weather.tempMax) + L"\u00B0 / " +
                                              number(weather.tempMin) + L"\u00B0" : L"\u2014");
        g_card.humidity.Text(weather.hasHumidity ? number(weather.humidity) + L"%" : L"\u2014");
        g_card.wind.Text(weather.hasWind ? number(weather.windSpeed) +
                             (weather.imperial ? L" mph" : L" km/h") : L"\u2014");
        if (g_card.feelsTile) g_card.feelsTile.Visibility(cfg.showFeelsLike ? Visibility::Visible : Visibility::Collapsed);
        if (g_card.rangeTile) g_card.rangeTile.Visibility(cfg.showHighLow ? Visibility::Visible : Visibility::Collapsed);
        if (g_card.humidityTile) g_card.humidityTile.Visibility(cfg.showHumidity ? Visibility::Visible : Visibility::Collapsed);
        if (g_card.windTile) g_card.windTile.Visibility(cfg.showWind ? Visibility::Visible : Visibility::Collapsed);
        if (g_card.row1) g_card.row1.Visibility((cfg.showFeelsLike || cfg.showHighLow) ? Visibility::Visible : Visibility::Collapsed);
        if (g_card.row2) g_card.row2.Visibility((cfg.showHumidity || cfg.showWind) ? Visibility::Visible : Visibility::Collapsed);
        if (g_card.tilesPanel) g_card.tilesPanel.Visibility(
            (cfg.showFeelsLike || cfg.showHighLow || cfg.showHumidity || cfg.showWind)
                ? Visibility::Visible : Visibility::Collapsed);
        if (g_card.rainCard) {
            bool showRain = cfg.showRainForecast && weather.valid && weather.hasRain;
            g_card.rainCard.Visibility(showRain ? Visibility::Visible : Visibility::Collapsed);
            if (showRain) {
                size_t count = std::min<size_t>(cfg.rainForecastHours, weather.rainHours.size());
                int maxNext = weather.rainChanceMax;
                for (size_t i = 0; i < count; ++i) maxNext = std::max(maxNext, weather.rainHours[i].chance);
                g_card.rainSummary.Text(maxNext > 0 ? L"High " + std::to_wstring(maxNext) + L"%"
                                                    : L"Dry today");
                for (size_t i = 0; i < g_card.rainBars.size(); ++i) {
                    auto& bar = g_card.rainBars[i];
                    bool active = i < count;
                    bar.col.Width(GridLength{active ? 1.0 : 0.0,
                                             active ? GridUnitType::Star : GridUnitType::Pixel});
                    bar.slot.Visibility(active ? Visibility::Visible : Visibility::Collapsed);
                    if (active) {
                        int ch = std::clamp(weather.rainHours[i].chance, 0, 100);
                        bar.fill.Height(std::max(2.0, 24.0 * ch / 100.0));
                        bar.fill.Opacity(ch > 0 ? 1.0 : 0.22);
                        bar.pct.Text(std::to_wstring(ch) + L"%");
                        bar.pct.Opacity(ch > 0 ? 1.0 : 0.55);
                        bar.hour.Text(weather.rainHours[i].label);
                    }
                }
            }
        }
    }

    // Paused is a resumable session. Stopped/closed sessions are idle.
    if (g_mediaBorder) {
        bool playing = media.status == PlaybackStatus::Playing;
        bool paused = media.status == PlaybackStatus::Paused;
        bool visible = cfg.showMedia && media.hasSession &&
                       (!cfg.hideMediaWhenIdle || playing || paused);
        g_mediaBorder.Visibility(visible ? Visibility::Visible : Visibility::Collapsed);
        if (visible) {
            auto glyph = playing ? L"\uE769" : L"\uE768";
            g_popup.playing = playing;
            g_playPauseIcon.Glyph(glyph);
            g_popup.playIcon.Glyph(glyph);
            UpdateModeButton(g_popup.shuffle, media.canShuffle, media.shuffled,
                             media.shuffled ? L"Shuffle on" : L"Shuffle off");
            UpdateModeButton(g_popup.prev, media.canPrevious, false, L"Previous");
            UpdateModeButton(g_popup.next, media.canNext, false, L"Next");
            bool one = media.repeat == RepeatMode::Track;
            g_popup.repeat.Content().as<FontIcon>().Glyph(one ? L"\uE8ED" : L"\uE8EE");
            UpdateModeButton(g_popup.repeat, media.canRepeat, media.repeat != RepeatMode::None,
                             one ? L"Repeat one" : media.repeat == RepeatMode::List
                                                     ? L"Repeat all" : L"Repeat off");
            auto modeVis = cfg.showShuffleRepeat ? Visibility::Visible : Visibility::Collapsed;
            g_popup.shuffle.Visibility(modeVis);
            g_popup.repeat.Visibility(modeVis);
            if (g_outputMeterCanvas) {
                g_outputMeterCanvas.Visibility(cfg.showOutputMeter ? Visibility::Visible : Visibility::Collapsed);
            }
            if (g_popup.thumbnail) {
                g_popup.thumbnail.Visibility(cfg.showTaskbarArtwork ? Visibility::Visible : Visibility::Collapsed);
            }
            if (g_popup.subtitle) {
                g_popup.subtitle.Visibility(cfg.showTaskbarSubtitle ? Visibility::Visible : Visibility::Collapsed);
            }
            if (g_taskbarPrevBtn && g_taskbarPlayBtn && g_taskbarNextBtn && g_taskbarControlsRow) {
                bool showAny = cfg.taskbarControls != L"none";
                bool showSkip = cfg.taskbarControls == L"prevPlayNext";
                g_taskbarControlsRow.Visibility(showAny ? Visibility::Visible : Visibility::Collapsed);
                g_taskbarPrevBtn.Visibility(showSkip ? Visibility::Visible : Visibility::Collapsed);
                g_taskbarNextBtn.Visibility(showSkip ? Visibility::Visible : Visibility::Collapsed);
                g_taskbarPrevBtn.IsEnabled(media.canPrevious);
                g_taskbarPrevBtn.Opacity(media.canPrevious ? 1.0 : 0.45);
                g_taskbarNextBtn.IsEnabled(media.canNext);
                g_taskbarNextBtn.Opacity(media.canNext ? 1.0 : 0.45);
            }
            std::wstring text = media.title.empty() ? L"Media" : media.title;
            g_popup.title.Text(text);
            auto app = PlayerName(media.appId);
            g_popup.source.Text(app);
            g_popup.subtitle.Text(media.artist.empty() ? app : media.artist);
            auto details = media.artist;
            if (!media.album.empty() && media.album != media.title) {
                if (!details.empty()) details += L" \u2014 ";
                details += media.album;
            }
            g_popup.artist.Text(details);
            g_popup.artist.Visibility(details.empty() ? Visibility::Collapsed : Visibility::Visible);
            g_popup.state.Text(playing ? L"Playing" : paused ? L"Paused" : L"Stopped");
            g_popup.dot.Opacity(playing ? 1.0 : 0.45);
            if (g_popup.track != media.track) {
                g_popup.track = media.track;
                g_popup.hasArtwork = false;
                g_popup.changedAt = 0;
                g_popup.levels.fill(0);
                DrawOutputLevel();
                for (auto cover : {g_popup.cover, g_popup.thumbnail}) {
                    cover.Background(MakeBrush(0x26, 131, 187, 255));
                    cover.Child().Visibility(Visibility::Visible);
                }
            }
            // SMTC can publish the thumbnail after the title and artist.
            if (!g_popup.hasArtwork && media.artwork) {
                try {
                    Imaging::BitmapImage bitmap;
                    bitmap.DecodePixelWidth(256);
                    bitmap.SetSourceAsync(media.artwork);
                    ImageBrush brush;
                    brush.ImageSource(bitmap);
                    brush.Stretch(Stretch::UniformToFill);
                    for (auto cover : {g_popup.cover, g_popup.thumbnail}) {
                        cover.Background(brush);
                        cover.Child().Visibility(Visibility::Collapsed);
                    }
                    g_popup.hasArtwork = true;
                } catch (winrt::hresult_error const& error) {
                    Wh_Log(L"Media thumbnail unavailable: %08X", error.code().value);
                }
            }
            UpdateTimeline();
            if (cfg.showPlayerSwitcher) {
                UpdatePlayerSwitcher(media.sessions);
            } else if (g_popup.switcher) {
                g_popup.switcher.Visibility(Visibility::Collapsed);
            }
            g_mediaTitle.MaxWidth(cfg.maxTitleWidth);
            g_popup.subtitle.MaxWidth(cfg.maxTitleWidth);
            g_mediaTitle.Text(text);
        } else {
            g_mediaHover.Close();
        }
    }
}

void QueueUiRefresh() {
    if (g_unloading.load()) {
        return;
    }
    CoreDispatcher dispatcher{nullptr};
    if (g_dispatcher) {
        dispatcher = g_dispatcher;
    }
    if (!dispatcher) {
        return;
    }
    try {
        dispatcher.RunAsync(CoreDispatcherPriority::Normal, [] {
            ApplySnapshotsToUi();
        });
    } catch (...) {
    }
}

void QueueSelectSession(std::wstring const& appId, size_t slot) {
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_pendingMediaCommand = MediaCommand::SelectSession;
        g_pendingSessionAppId = appId;
        g_pendingSessionSlot = slot;
    }
    if (g_commandEvent) {
        SetEvent(g_commandEvent);
    }
}

void UpdatePlayerSwitcher(std::vector<SessionEntry> const& sessions) {
    if (!g_popup.switcher) return;
    if (sessions.size() <= 1) {
        g_popup.switcher.Visibility(Visibility::Collapsed);
        if (!g_popup.switcherKey.empty()) {
            g_switcherClicks.clear();
            g_popup.switcher.Children().Clear();
            g_popup.switcherKey.clear();
        }
        return;
    }
    std::wstring key;
    for (auto const& s : sessions) {
        key += s.appId + L"#" + std::to_wstring(s.slot) +
               (s.playing ? L":P" : L":p") + (s.selected ? L":S|" : L":s|");
    }
    g_popup.switcher.Visibility(Visibility::Visible);
    if (key == g_popup.switcherKey) return;
    g_popup.switcherKey = key;
    g_switcherClicks.clear();
    g_popup.switcher.Children().Clear();

    for (auto const& entry : sessions) {
        StackPanel chipContent;
        chipContent.Orientation(Orientation::Horizontal);
        chipContent.Spacing(5);
        chipContent.VerticalAlignment(VerticalAlignment::Center);
        if (entry.playing) {
            Border dot;
            dot.Width(5);
            dot.Height(5);
            dot.CornerRadius(CornerRadius{3, 3, 3, 3});
            dot.VerticalAlignment(VerticalAlignment::Center);
            dot.Background(MakeBrush(255, 111, 204, 255));
            chipContent.Children().Append(dot);
        }
        auto lbl = WidgetText(entry.label.c_str(), 11, entry.selected);
        lbl.Opacity(entry.selected ? 1.0 : 0.78);
        chipContent.Children().Append(lbl);

        Button chip;
        chip.Content(chipContent);
        chip.BorderThickness(Thickness{0, 0, 0, 0});
        chip.CornerRadius(CornerRadius{4, 4, 4, 4});
        chip.Padding(Thickness{10, 4, 10, 4});
        chip.MinWidth(0);
        chip.MinHeight(0);
        chip.Background(entry.selected
            ? MakeBrush(0x34, 126, 210, 255)
            : LookupThemeBrush(L"SubtleFillColorSecondaryBrush",
                               ColorHelper::FromArgb(0x0F, 0xFF, 0xFF, 0xFF)));
        chip.Resources().Insert(winrt::box_value(L"ButtonBackgroundPointerOver"),
            entry.selected
                ? MakeBrush(0x42, 126, 210, 255)
                : LookupThemeBrush(L"SubtleFillColorTertiaryBrush",
                                   ColorHelper::FromArgb(0x0A, 0xFF, 0xFF, 0xFF)));
        chip.Resources().Insert(winrt::box_value(L"ButtonBackgroundPressed"),
            entry.selected
                ? MakeBrush(0x48, 126, 210, 255)
                : LookupThemeBrush(L"SubtleFillColorTertiaryBrush",
                                   ColorHelper::FromArgb(0x0A, 0xFF, 0xFF, 0xFF)));
        Automation::AutomationProperties::SetName(
            chip, entry.selected ? entry.label + L" (active)" : L"Switch to " + entry.label);
        std::wstring appId = entry.appId;
        size_t slot = entry.slot;
        g_switcherClicks.push_back(chip.Click(winrt::auto_revoke,
            [appId, slot](IInspectable const&, RoutedEventArgs const&) {
                QueueSelectSession(appId, slot);
            }));
        g_popup.switcher.Children().Append(chip);
    }
}

void QueueMediaCommand(MediaCommand cmd) {
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_pendingMediaCommand = cmd;
        g_commandTrack = g_popup.track;
        g_requestPause = g_popup.playing;
    }
    if (g_commandEvent) {
        SetEvent(g_commandEvent);
    }
}

Button MakeIconButton(PCWSTR glyph, PCWSTR name, MediaCommand command, bool large,
                      FontIcon* outIcon = nullptr) {
    FontIcon icon;
    icon.FontFamily(FontFamily(L"Segoe Fluent Icons, Segoe MDL2 Assets"));
    icon.FontSize(large ? 16.0 : 12.0);
    icon.Glyph(glyph);
    icon.Foreground(MakeBrush(0xE6, 0xED, 0xED, 0xEF));
    if (outIcon) {
        *outIcon = icon;
    }

    Button btn;
    btn.Content(icon);
    btn.Background(MakeBrush(0x00, 0x00, 0x00, 0x00));
    btn.BorderThickness(Thickness{0.0, 0.0, 0.0, 0.0});
    const bool primary = large && command == MediaCommand::TogglePlayPause;
    double size = primary ? 44 : large ? 38 : 24;
    double radius = primary ? 22 : 4;
    btn.CornerRadius(CornerRadius{radius, radius, radius, radius});
    btn.Padding(Thickness{});
    btn.Width(size);
    btn.Height(size);
    if (primary) {
        btn.Name(L"OledPlaybackGlass");
        btn.Background(MakeBrush(0x74, 72, 177, 246));
        icon.Foreground(MakeBrush(255, 247, 252, 255));
        icon.FontSize(18);
        btn.Resources().Insert(winrt::box_value(L"ButtonBackgroundPointerOver"), MakeBrush(0x98, 76, 180, 245));
        btn.Resources().Insert(winrt::box_value(L"ButtonBackgroundPressed"), MakeBrush(0xA0, 54, 130, 193));
    } else {
        btn.Resources().Insert(winrt::box_value(L"ButtonBackgroundPointerOver"),
            LookupThemeBrush(L"SubtleFillColorSecondaryBrush",
                             ColorHelper::FromArgb(0x0F, 0xFF, 0xFF, 0xFF)));
        btn.Resources().Insert(winrt::box_value(L"ButtonBackgroundPressed"),
            LookupThemeBrush(L"SubtleFillColorTertiaryBrush",
                             ColorHelper::FromArgb(0x0A, 0xFF, 0xFF, 0xFF)));
        btn.Resources().Insert(winrt::box_value(L"ButtonBackgroundDisabled"), MakeBrush(0, 0, 0, 0));
    }
    btn.MinWidth(0.0);
    btn.MinHeight(0.0);
    btn.VerticalAlignment(VerticalAlignment::Center);
    Automation::AutomationProperties::SetName(btn, name);
    g_buttonClicks.push_back(btn.Click(winrt::auto_revoke, [command](IInspectable const&, RoutedEventArgs const&) {
        QueueMediaCommand(command);
    }));
    return btn;
}

StackPanel MediaControls(FontIcon& playIcon, bool large) {
    StackPanel row;
    row.Orientation(Orientation::Horizontal);
    row.HorizontalAlignment(HorizontalAlignment::Center);
    row.Spacing(large ? 7 : 0);
    if (large) {
        g_popup.shuffle = MakeIconButton(L"\uE8B1", L"Shuffle", MediaCommand::Shuffle, true);
        row.Children().Append(g_popup.shuffle);
        g_popup.prev = MakeIconButton(L"\uE892", L"Previous", MediaCommand::Previous, true);
        row.Children().Append(g_popup.prev);
        row.Children().Append(MakeIconButton(L"\uE768", L"Play / Pause",
                                             MediaCommand::TogglePlayPause, true, &playIcon));
        g_popup.next = MakeIconButton(L"\uE893", L"Next", MediaCommand::Next, true);
        row.Children().Append(g_popup.next);
        g_popup.repeat = MakeIconButton(L"\uE8EE", L"Repeat", MediaCommand::Repeat, true);
        row.Children().Append(g_popup.repeat);
    } else {
        g_taskbarPrevBtn = MakeIconButton(L"\uE892", L"Previous", MediaCommand::Previous, false);
        g_taskbarPlayBtn = MakeIconButton(L"\uE768", L"Play / Pause",
                                          MediaCommand::TogglePlayPause, false, &playIcon);
        g_taskbarNextBtn = MakeIconButton(L"\uE893", L"Next", MediaCommand::Next, false);
        row.Children().Append(g_taskbarPrevBtn);
        row.Children().Append(g_taskbarPlayBtn);
        row.Children().Append(g_taskbarNextBtn);
        g_taskbarControlsRow = row;
    }
    return row;
}

void OpenHoverCard(HoverCard& card) {
    if (g_unloading.load() || !card.anchor || card.anchor.Visibility() != Visibility::Visible) return;
    if (card.flyout.IsOpen()) {
        if (card.isClosing) card.AnimatePopup(true);
        return;
    }
    bool weather = &card == &g_weatherHover;
    (weather ? g_mediaHover : g_weatherHover).Close(true);
    card.AnimateHover(true);
    auto root = card.anchor.XamlRoot();
    auto origin = card.anchor.TransformToVisual(root.Content()).TransformPoint({0, 0});
    card.scale = root.RasterizationScale();
    RECT tray{};
    if (!GetWindowRect(FindWindowW(L"Shell_TrayWnd", nullptr), &tray)) return;
    LONG x = tray.left + LONG(origin.X * card.scale);
    LONG y = tray.top + LONG(origin.Y * card.scale);
    card.anchorRect = {x, y, x + LONG(card.anchor.ActualWidth() * card.scale), tray.bottom};
    card.outsideSince = 0;
    card.opening = false;
    card.dragInCard = false;
    card.wasLbtnDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    if (!weather) {
        g_timelineVisible.store(true);
        DrawOutputLevel();
        UpdateTimeline();
        SetEvent(g_mediaEvent);
    }
    // A non-modal XAML popup leaves the pill and its controls clickable.
    // Native Flyout light-dismiss would consume the first transport click.
    card.flyout.XamlRoot(root);
    card.shell.Measure({512, 1024});
    double shellW = card.shell.DesiredSize().Width;
    double shellH = card.shell.DesiredSize().Height;
    double rootW = root.Size().Width;
    double anchorCenter = origin.X + card.anchor.ActualWidth() * 0.5;
    double hx = (!weather && SnapshotSettings().centerMediaPopup)
                    ? (anchorCenter - shellW * 0.5)
                    : origin.X;
    if (rootW > shellW + 16) hx = std::clamp(hx, 8.0, rootW - shellW - 8.0);
    double vy = -10.0 - shellH;
    card.flyout.HorizontalOffset(hx);
    card.flyout.VerticalOffset(vy);
    card.UpdatePopupBounds(hx, vy, shellW, shellH);
    card.StopPopupAnim();
    card.isClosing = false;
    card.shell.IsHitTestVisible(true);
    card.shell.Opacity(0.0);
    card.shellTransform.ScaleX(0.95);
    card.shellTransform.ScaleY(0.95);
    card.shellTransform.TranslateY(10.0);
    card.flyout.IsOpen(true);
    card.AnimatePopup(true);
    g_cardVisible.store(true);
    card.timer.Interval(std::chrono::milliseconds(50));
    card.timer.Start();
    if (weather && g_weatherEvent) {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_weatherSnapshot.failed) SetEvent(g_weatherEvent);
    }
}

void AttachHoverCard(HoverCard& card, FrameworkElement const& anchor,
                     UIElement const& flyoutContent) {
    Border flyoutShell;
    // Taskbar Styler supplies the same backdrop blur as thumbnail previews.
    // Keep a native acrylic fallback for standalone use.
    flyoutShell.Name(L"OledShellHoverGlass");
    winrt::Windows::UI::Xaml::Media::AcrylicBrush glassBrush;
    glassBrush.BackgroundSource(winrt::Windows::UI::Xaml::Media::AcrylicBackgroundSource::HostBackdrop);
    glassBrush.TintColor(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x14, 0x14, 0x18));
    glassBrush.TintOpacity(0.0);
    glassBrush.TintLuminosityOpacity(0.55);
    glassBrush.FallbackColor(winrt::Windows::UI::ColorHelper::FromArgb(0xFF, 0x20, 0x20, 0x24));
    flyoutShell.Background(glassBrush);
    flyoutShell.CornerRadius(CornerRadius{8.0, 8.0, 8.0, 8.0});
    flyoutShell.Padding(Thickness{16.0, 13.0, 16.0, 13.0});
    flyoutShell.RenderTransformOrigin(Point{&card == &g_mediaHover ? 0.5f : 0.25f, 1.0f});
    CompositeTransform shellTransform;
    flyoutShell.RenderTransform(shellTransform);
    flyoutShell.Child(flyoutContent);

    Primitives::Popup flyout;
    flyout.ShouldConstrainToRootBounds(false);
    flyout.IsLightDismissEnabled(false);
    flyout.Child(flyoutShell);
    card.resized = flyoutShell.SizeChanged([&card](auto const&, SizeChangedEventArgs const& args) {
        if (card.flyout && card.flyout.IsOpen()) {
            double hx = card.flyout.HorizontalOffset();
            if (&card == &g_mediaHover && SnapshotSettings().centerMediaPopup &&
                card.anchor && card.anchor.XamlRoot()) {
                auto root = card.anchor.XamlRoot();
                auto origin = card.anchor.TransformToVisual(root.Content()).TransformPoint({0, 0});
                double w = args.NewSize().Width;
                double rootW = root.Size().Width;
                hx = origin.X + card.anchor.ActualWidth() * 0.5 - w * 0.5;
                if (rootW > w + 16) hx = std::clamp(hx, 8.0, rootW - w - 8.0);
                card.flyout.HorizontalOffset(hx);
            }
            double vy = -10.0 - args.NewSize().Height;
            card.flyout.VerticalOffset(vy);
            card.UpdatePopupBounds(hx, vy, args.NewSize().Width, args.NewSize().Height);
        }
    });
    card.anchor = anchor;
    card.shell = flyoutShell;
    card.shellTransform = shellTransform;
    card.flyout = flyout;
    card.shellEnter = flyoutShell.PointerEntered([&card](auto const&, auto const&) {
        card.pointerInPopup = true;
        card.outsideSince = 0;
        if (card.isClosing) card.AnimatePopup(true);
    });
    card.shellExit = flyoutShell.PointerExited([&card](auto const&, auto const&) {
        card.pointerInPopup = false;
    });
    card.timer = DispatcherTimer();
    card.closed = flyout.Closed([&card](auto const&, auto const&) {
        card.StopPopupAnim();
        card.isClosing = false;
        card.timer.Stop();
        card.dragInCard = false;
        card.pointerInPopup = false;
        card.AnimateHover(false);
        auto& other = &card == &g_weatherHover ? g_mediaHover : g_weatherHover;
        g_cardVisible.store(other.flyout && other.flyout.IsOpen());
        if (&card == &g_mediaHover) {
            g_timelineVisible.store(false);
            if (g_levelEvent) SetEvent(g_levelEvent);
            g_popup.changedAt = 0;
        }
    });
    card.tick = card.timer.Tick([&card](auto const&, auto const&) {
        if (g_unloading.load()) return;
        try {
            if (card.opening) {
                card.timer.Stop();
                OpenHoverCard(card);
                return;
            }
            if (!card.flyout.IsOpen() || !card.anchor ||
                card.anchor.Visibility() != Visibility::Visible) {
                card.Close();
                g_cardVisible.store(false);
                return;
            }
            if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
                card.Close();
                return;
            }
            if (&card == &g_mediaHover) {
                UpdateTimeline();
                if (g_popup.playing) DrawOutputLevel();
            }
            int zone = card.PointerZone();
            bool inRange = (zone == 0);
            bool lbtnDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
            bool clickedNow = lbtnDown && !card.wasLbtnDown;
            card.wasLbtnDown = lbtnDown;
            if (!lbtnDown) card.dragInCard = false;
            else if (clickedNow && inRange) card.dragInCard = true;
            else if (clickedNow && !inRange) {
                // Clicking anywhere outside closes immediately instead of lingering.
                card.Close();
                return;
            }
            bool holdOpen = inRange || (lbtnDown && (card.dragInCard || (&card == &g_mediaHover && g_popup.changedAt)));
            if (holdOpen) {
                card.outsideSince = 0;
            } else if (!card.outsideSince) {
                card.outsideSince = GetTickCount64();
            } else {
                ULONGLONG graceMs = (zone == 2) ? 90 : 180;
                if (GetTickCount64() - card.outsideSince >= graceMs) card.Close();
            }
        } catch (winrt::hresult_error const& ex) {
            card.timer.Stop();
            card.dragInCard = false;
            card.pointerInPopup = false;
            card.AnimateHover(false);
            g_cardVisible.store(false);
            if (&card == &g_mediaHover) g_timelineVisible.store(false);
            Wh_Log(L"Taskbar hover card unavailable: 0x%08X", ex.code().value);
        }
    });
    card.enter = anchor.PointerEntered([&card](auto const&, auto const&) {
        card.pointerInAnchor = true;
        card.outsideSince = 0;
        if (card.isClosing && card.flyout && card.flyout.IsOpen()) {
            card.AnimatePopup(true);
            return;
        }
        card.AnimateHover(true);
        // Instant cross-switch when the other popup is already open (or closing).
        auto& other = &card == &g_weatherHover ? g_mediaHover : g_weatherHover;
        if (SnapshotSettings().instantPopupSwitch && other.flyout && other.flyout.IsOpen()) {
            try { OpenHoverCard(card); } catch (winrt::hresult_error const&) {}
            return;
        }
        card.Schedule();
    });
    // XAML sends PointerExited to the anchor when it opens the popup layer,
    // even with a stationary mouse. Only cancel a pending open here.
    card.exit = anchor.PointerExited([&card](auto const&, auto const&) {
        if (card.timer && card.opening) {
            card.timer.Stop();
            card.opening = false;
        }
        if (!card.flyout || !card.flyout.IsOpen()) {
            card.pointerInAnchor = false;
            card.AnimateHover(false);
        }
    });
}

Border PlayerArtwork(bool compact) {
    Border tile;
    double size = compact ? 24 : 108;
    double r = compact ? 4 : 8;
    tile.Width(size);
    tile.Height(size);
    tile.CornerRadius(CornerRadius{r, r, r, r});
    tile.VerticalAlignment(VerticalAlignment::Center);
    auto note = WidgetText(L"\uE8D6", compact ? 13 : 42, true);
    note.FontFamily(FontFamily(L"Segoe Fluent Icons, Segoe MDL2 Assets"));
    note.HorizontalAlignment(HorizontalAlignment::Center);
    note.Foreground(MakeBrush(0xEE, 150, 215, 255));
    tile.Child(note);
    return tile;
}

void BuildAndInjectWidget(Panel const& rootGrid) {
    // Avoid double injection.
    for (auto child : rootGrid.Children()) {
        if (auto fe = child.try_as<FrameworkElement>()) {
            if (fe.Name() == kRootWidgetName) {
                return;
            }
        }
    }

    Settings cfg = SnapshotSettings();

    StackPanel root;
    root.Name(kRootWidgetName);
    root.Orientation(Orientation::Horizontal);
    root.VerticalAlignment(VerticalAlignment::Center);
    root.HorizontalAlignment(HorizontalAlignment::Left);
    root.Spacing(6.0);
    root.Margin(Thickness{cfg.leftMargin, 0.0, 0.0, 0.0});
    Canvas::SetZIndex(root, 10);

    // Weather pill
    StackPanel weatherContent;
    weatherContent.Orientation(Orientation::Horizontal);
    weatherContent.Spacing(5.0);
    weatherContent.VerticalAlignment(VerticalAlignment::Center);

    TextBlock weatherGlyph;
    weatherGlyph.FontFamily(FontFamily(L"Segoe Fluent Icons, Segoe MDL2 Assets"));
    weatherGlyph.FontSize(14.0);
    weatherGlyph.Foreground(MakeBrush(0xE6, 0xED, 0xED, 0xEF));
    weatherGlyph.VerticalAlignment(VerticalAlignment::Center);
    weatherGlyph.Text(L"\uE753");

    TextBlock weatherText;
    weatherText.FontFamily(FontFamily(L"Segoe UI Variable Text, Segoe UI"));
    weatherText.FontSize(12.5);
    weatherText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    weatherText.Foreground(MakeBrush(0xF0, 0xED, 0xED, 0xEF));
    weatherText.VerticalAlignment(VerticalAlignment::Center);
    weatherText.Text(L"...\u00B0");

    weatherContent.Children().Append(weatherGlyph);
    weatherContent.Children().Append(weatherText);
    weatherContent.Margin(Thickness{10, 0, 10, 0});

    Border weatherHoverBg = MakeWindowsTaskbarHoverLayer();

    Grid weatherHost;
    weatherHost.MinHeight(40.0);
    weatherHost.Children().Append(weatherHoverBg);
    weatherHost.Children().Append(weatherContent);

    Button weatherBtn;
    weatherBtn.Name(L"OledWeatherGlass");
    weatherBtn.Content(weatherHost);
    weatherBtn.Background(MakeBrush(0, 0, 0, 0));
    weatherBtn.Resources().Insert(winrt::box_value(L"ButtonBackgroundPointerOver"), MakeBrush(0, 0, 0, 0));
    weatherBtn.Resources().Insert(winrt::box_value(L"ButtonBackgroundPressed"), MakeBrush(0, 0, 0, 0));
    weatherBtn.BorderThickness(Thickness{0, 0, 0, 0});
    weatherBtn.CornerRadius(CornerRadius{4, 4, 4, 4});
    weatherBtn.Padding(Thickness{0, 0, 0, 0});
    weatherBtn.MinWidth(0.0);
    weatherBtn.MinHeight(40.0);
    weatherBtn.HorizontalContentAlignment(HorizontalAlignment::Stretch);
    weatherBtn.VerticalContentAlignment(VerticalAlignment::Stretch);
    weatherBtn.VerticalAlignment(VerticalAlignment::Center);

    WeatherCard card;
    auto flyoutContent = BuildWeatherCard(card);

    // Keep keyboard activation available without requiring a mouse click.
    g_buttonClicks.push_back(weatherBtn.Click(winrt::auto_revoke, [](auto const&, auto const&) {
        if (g_weatherButton && g_weatherButton.FocusState() == FocusState::Keyboard) {
            try { OpenHoverCard(g_weatherHover); } catch (winrt::hresult_error const&) {}
        }
    }));

    // Media pill (starts collapsed until SMTC reports active playback)
    StackPanel mediaContent;
    mediaContent.Orientation(Orientation::Horizontal);
    mediaContent.Spacing(2.0);
    mediaContent.VerticalAlignment(VerticalAlignment::Center);

    FontIcon playIcon{nullptr};
    g_popup.thumbnail = PlayerArtwork(true);
    mediaContent.Children().Append(g_popup.thumbnail);

    StackPanel player;
    player.Width(kPlayerWidth);
    player.Spacing(6);

    Grid header;
    StackPanel heading;
    heading.Children().Append(WidgetText(L"Now playing", 16, true));
    g_popup.source = WidgetText(L"", 12);
    g_popup.source.MaxWidth(236);
    g_popup.source.HorizontalAlignment(HorizontalAlignment::Left);
    heading.Children().Append(g_popup.source);
    header.Children().Append(heading);

    Border badge;
    badge.Background(LookupThemeBrush(
        L"SubtleFillColorSecondaryBrush", ColorHelper::FromArgb(0x0F, 0xFF, 0xFF, 0xFF)));
    badge.CornerRadius(CornerRadius{4, 4, 4, 4});
    badge.Padding(Thickness{10, 5, 10, 5});
    badge.HorizontalAlignment(HorizontalAlignment::Right);
    badge.VerticalAlignment(VerticalAlignment::Center);
    StackPanel status;
    status.Orientation(Orientation::Horizontal);
    status.Spacing(6);
    g_popup.dot = Border();
    g_popup.dot.Width(7);
    g_popup.dot.Height(7);
    g_popup.dot.CornerRadius(CornerRadius{4, 4, 4, 4});
    g_popup.dot.VerticalAlignment(VerticalAlignment::Center);
    g_popup.dot.Background(MakeBrush(255, 111, 204, 255));
    status.Children().Append(g_popup.dot);
    g_popup.state = WidgetText(L"", 12, true);
    status.Children().Append(g_popup.state);
    badge.Child(status);
    g_mediaBadge = badge;
    header.Children().Append(badge);
    player.Children().Append(header);

    // Compact player switcher row (only visible when multiple players exist).
    g_popup.switcher = StackPanel();
    g_popup.switcher.Orientation(Orientation::Horizontal);
    g_popup.switcher.Spacing(7);
    g_popup.switcher.Visibility(Visibility::Collapsed);
    ScrollViewer switcherScroll;
    switcherScroll.Margin(Thickness{0, 5, 0, 0});
    switcherScroll.Content(g_popup.switcher);
    switcherScroll.HorizontalScrollMode(ScrollMode::Auto);
    switcherScroll.HorizontalScrollBarVisibility(ScrollBarVisibility::Hidden);
    switcherScroll.VerticalScrollMode(ScrollMode::Disabled);
    switcherScroll.VerticalScrollBarVisibility(ScrollBarVisibility::Disabled);
    g_switcherScroll = switcherScroll;
    player.Children().Append(switcherScroll);

    StackPanel track;
    track.Margin(Thickness{0, 7, 0, 1});
    track.Orientation(Orientation::Horizontal);
    track.Spacing(16);
    g_popup.cover = PlayerArtwork(false);
    track.Children().Append(g_popup.cover);
    StackPanel metadata;
    metadata.Width(kPlayerWidth - 124);
    metadata.VerticalAlignment(VerticalAlignment::Center);
    metadata.Spacing(5);
    g_popup.title = WidgetText(L"", 18, true);
    g_popup.title.TextWrapping(TextWrapping::WrapWholeWords);
    g_popup.title.MaxLines(3);
    g_popup.artist = WidgetText(L"", 13);
    g_popup.artist.TextWrapping(TextWrapping::WrapWholeWords);
    g_popup.artist.MaxLines(2);
    metadata.Children().Append(g_popup.title);
    metadata.Children().Append(g_popup.artist);
    track.Children().Append(metadata);
    player.Children().Append(track);

    Canvas meter;
    meter.Height(30);
    meter.IsHitTestVisible(false);
    g_popup.fill = Shapes::Polygon();
    g_popup.fill.Fill(MakeBrush(0x36, 91, 188, 255));
    g_popup.line = Shapes::Polyline();
    g_popup.line.Stroke(MakeBrush(0xE8, 106, 207, 255));
    g_popup.line.StrokeThickness(1.8);
    meter.Children().Append(g_popup.fill);
    meter.Children().Append(g_popup.line);
    g_outputMeterCanvas = meter;
    player.Children().Append(meter);

    g_popup.timeline = Grid();
    g_popup.slider = Slider();
    g_popup.slider.Foreground(MakeBrush(255, 133, 210, 255));
    g_popup.slider.Resources().Insert(winrt::box_value(L"SliderThumbBackground"), MakeBrush(255, 185, 232, 255));
    g_popup.slider.StepFrequency(1);
    g_popup.slider.IsThumbToolTipEnabled(false);
    Automation::AutomationProperties::SetName(g_popup.slider, L"Seek in track");
    g_popup.elapsed = WidgetText(L"0:00", 12);
    g_popup.duration = WidgetText(L"0:00", 12);
    g_popup.elapsed.HorizontalAlignment(HorizontalAlignment::Left);
    g_popup.duration.HorizontalAlignment(HorizontalAlignment::Right);
    g_popup.timeline.Children().Append(g_popup.elapsed);
    g_popup.timeline.Children().Append(g_popup.duration);
    g_popup.timeline.Children().Append(g_popup.slider);
    g_popup.changed = g_popup.slider.ValueChanged([](auto const&, Primitives::RangeBaseValueChangedEventArgs const& args) {
        if (g_popup.updating || !g_timelineVisible.load() || g_unloading.load()) return;
        g_popup.changedAt = GetTickCount64();
        g_popup.elapsed.Text(TimeLabel(args.NewValue()));
    });
    player.Children().Append(g_popup.timeline);
    auto controls = MediaControls(g_popup.playIcon, true);
    controls.Margin(Thickness{0, 0, 0, 3});
    player.Children().Append(controls);

    StackPanel caption;
    caption.Margin(Thickness{5, 0, 6, 0});
    auto titleText = WidgetText(L"", 12, true);
    titleText.MaxWidth(cfg.maxTitleWidth);
    titleText.LineHeight(14);
    g_popup.subtitle = WidgetText(L"", 10.5);
    g_popup.subtitle.MaxWidth(cfg.maxTitleWidth);
    g_popup.subtitle.LineHeight(13);
    caption.Children().Append(titleText);
    caption.Children().Append(g_popup.subtitle);

    // Keep ordinary clicks in the audio card. Ctrl+click focuses the app.
    Button titleBtn;
    // Keep native button semantics without painting a second hover pill.
    titleBtn.Resources().Insert(winrt::box_value(L"ButtonBackgroundPointerOver"), MakeBrush(0, 0, 0, 0));
    titleBtn.Resources().Insert(winrt::box_value(L"ButtonBackgroundPressed"), MakeBrush(0, 0, 0, 0));
    titleBtn.Content(caption);
    titleBtn.Background(MakeBrush(0x00, 0x00, 0x00, 0x00));
    titleBtn.BorderThickness(Thickness{0.0, 0.0, 0.0, 0.0});
    titleBtn.CornerRadius(CornerRadius{5.0, 5.0, 5.0, 5.0});
    titleBtn.Padding(Thickness{});
    titleBtn.MinWidth(0.0);
    titleBtn.MinHeight(0.0);
    titleBtn.VerticalAlignment(VerticalAlignment::Center);
    Automation::AutomationProperties::SetHelpText(titleBtn, L"Open player controls. Ctrl+click to focus app.");
    g_buttonClicks.push_back(titleBtn.Click(winrt::auto_revoke, [](auto const&, auto const&) {
        if ((GetKeyState(VK_CONTROL) & 0x8000) || SnapshotSettings().focusOnTitleClick) {
            QueueMediaCommand(MediaCommand::FocusApp);
        } else if (!g_mediaHover.flyout.IsOpen()) {
            g_mediaHover.Schedule();
        }
    }));

    mediaContent.Children().Append(titleBtn);
    mediaContent.Children().Append(MediaControls(playIcon, false));

    mediaContent.Margin(Thickness{8, 0, 8, 0});

    Border mediaHoverBg = MakeWindowsTaskbarHoverLayer();

    Grid mediaHost;
    mediaHost.MinHeight(40.0);
    mediaHost.Children().Append(mediaHoverBg);
    mediaHost.Children().Append(mediaContent);

    Border mediaBorder;
    mediaBorder.Name(L"OledMediaGlass");
    mediaBorder.Background(MakeBrush(0, 0, 0, 0));
    mediaBorder.BorderBrush(MakeBrush(0x00, 0x00, 0x00, 0x00));
    mediaBorder.BorderThickness(Thickness{0.0, 0.0, 0.0, 0.0});
    mediaBorder.CornerRadius(CornerRadius{4, 4, 4, 4});
    mediaBorder.Padding(Thickness{0, 0, 0, 0});
    mediaBorder.MinHeight(40.0);
    mediaBorder.VerticalAlignment(VerticalAlignment::Center);
    mediaBorder.Visibility(Visibility::Collapsed);
    g_mediaWheel = mediaBorder.PointerWheelChanged(winrt::auto_revoke, [](IInspectable const&, winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const& e) {
        auto point = e.GetCurrentPoint(nullptr);
        int delta = point.Properties().MouseWheelDelta();
        if (delta == 0) return;
        Settings cur = SnapshotSettings();
        if (cur.scrollAdjustsVolume) {
            BYTE vk = delta > 0 ? VK_VOLUME_UP : VK_VOLUME_DOWN;
            keybd_event(vk, 0, 0, 0);
            keybd_event(vk, 0, KEYEVENTF_KEYUP, 0);
        } else {
            QueueMediaCommand(delta > 0 ? MediaCommand::Previous : MediaCommand::Next);
        }
        e.Handled(true);
    });
    mediaBorder.Child(mediaHost);

    g_weatherHover.hoverBg = weatherHoverBg;
    g_mediaHover.hoverBg = mediaHoverBg;
    AttachHoverCard(g_weatherHover, weatherBtn, flyoutContent);
    AttachHoverCard(g_mediaHover, mediaBorder, player);
    root.Children().Append(weatherBtn);
    root.Children().Append(mediaBorder);

    // Ensure Grid spans column 0 with left alignment and doesn't shift taskbar icons.
    if (rootGrid.try_as<Grid>()) {
        Grid::SetColumn(root, 0);
        Grid::SetRow(root, 0);
    }

    g_parentPanel = winrt::make_weak(rootGrid);
    rootGrid.Children().Append(root);
    g_rootWidget = root;
    g_weatherButton = weatherBtn;
    g_weatherHost = weatherHost;
    g_weatherContent = weatherContent;
    g_weatherHoverBg = weatherHoverBg;
    g_weatherGlyph = weatherGlyph;
    g_weatherText = weatherText;
    g_card = std::move(card);
    g_mediaBorder = mediaBorder;
    g_mediaHost = mediaHost;
    g_mediaContent = mediaContent;
    g_mediaHoverBg = mediaHoverBg;
    g_playPauseIcon = playIcon;
    g_mediaTitle = titleText;
    g_lastMediaFirst = false;

    ApplySnapshotsToUi();
    g_attached.store(true);
    Wh_Log(L"Injected native XAML left-side widget into TaskbarFrame > Grid#RootGrid");
}

void RemoveWidgetOnUiThread();

bool TryAttachOnUiThread(HWND taskbarWnd) {
    if (g_unloading.load() || g_attached.load() || !taskbarWnd) {
        return false;
    }
    try {
        XamlRoot xamlRoot = GetTaskbarXamlRoot(taskbarWnd);
        if (!xamlRoot) {
            return false;
        }
        auto root = xamlRoot.Content().try_as<FrameworkElement>();
        if (!root) {
            return false;
        }
        auto frame = FindChildByClassName(root, L"Taskbar.TaskbarFrame");
        auto rootGridElem = frame ? FindChildByName(frame, L"RootGrid")
                                  : FindChildByName(root, L"RootGrid");
        auto panel = rootGridElem.try_as<Panel>();
        if (!panel) {
            return false;
        }
        g_dispatcher = panel.Dispatcher();
        BuildAndInjectWidget(panel);
        return g_attached.load();
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"TryAttachOnUiThread failed: 0x%08X %s", ex.code().value, ex.message().c_str());
        // Explorer can still be measuring the taskbar on its first layout.
        // Revoke the partially built tree before the next attachment attempt.
        RemoveWidgetOnUiThread();
        return false;
    } catch (...) {
        RemoveWidgetOnUiThread();
        return false;
    }
}

void RemoveWidgetOnUiThread() {
    g_cardVisible.store(false);
    g_timelineVisible.store(false);
    if (g_popup.slider) g_popup.slider.ValueChanged(g_popup.changed);
    g_buttonClicks.clear();
    g_switcherClicks.clear();
    g_mediaWheel.revoke();
    try {
        g_weatherHover.Detach();
    } catch (...) {
        Wh_Log(L"Weather flyout already detached");
    }
    try {
        g_mediaHover.Detach();
    } catch (...) {
        Wh_Log(L"Media flyout already detached");
    }
    try {
        if (auto parent = g_parentPanel.get()) {
            auto children = parent.Children();
            for (int i = static_cast<int>(children.Size()) - 1; i >= 0; i--) {
                if (auto fe = children.GetAt(i).try_as<FrameworkElement>()) {
                    if (fe.Name() == kRootWidgetName) {
                        children.RemoveAt(i);
                    }
                }
            }
        }
    } catch (...) {
    }
    g_playPauseIcon = nullptr;
    g_taskbarControlsRow = nullptr;
    g_taskbarPrevBtn = nullptr;
    g_taskbarPlayBtn = nullptr;
    g_taskbarNextBtn = nullptr;
    g_mediaTitle = nullptr;
    g_mediaBorder = nullptr;
    g_mediaHost = nullptr;
    g_mediaContent = nullptr;
    g_mediaHoverBg = nullptr;
    g_mediaBadge = nullptr;
    g_outputMeterCanvas = nullptr;
    g_switcherScroll = nullptr;
    g_weatherText = nullptr;
    g_weatherGlyph = nullptr;
    g_weatherHost = nullptr;
    g_weatherContent = nullptr;
    g_weatherHoverBg = nullptr;
    g_card = {};
    g_popup = {};
    g_weatherButton = nullptr;
    g_rootWidget = nullptr;
    g_parentPanel = nullptr;
    g_dispatcher = nullptr;
    g_lastMediaFirst = false;
    g_attached.store(false);
}

// --- Background MTA Thread: Event-Driven SMTC + Low-Frequency Weather -------

void UpdateMediaSnapshotFromManager(
    GlobalSystemMediaTransportControlsSessionManager const& mgr,
    GlobalSystemMediaTransportControlsSession& trackedSession,
    winrt::event_token& playbackToken,
    winrt::event_token& propsToken,
    winrt::event_token& timelineToken) {
    MediaSnapshot snap;
    GlobalSystemMediaTransportControlsSession chosen{nullptr};

    bool hasPreferred = false;
    std::wstring preferredAppId;
    size_t preferredSlot = 0;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        hasPreferred = g_hasPreferredSession;
        preferredAppId = g_preferredAppId;
        preferredSlot = g_preferredSlot;
    }

    struct RawSession {
        GlobalSystemMediaTransportControlsSession session{nullptr};
        std::wstring appId;
        size_t slot = 0;
        PlaybackStatus status = PlaybackStatus::Closed;
    };
    std::vector<RawSession> allSessions;
    try {
        if (mgr) {
            for (auto const& s : mgr.GetSessions()) {
                auto info = s.GetPlaybackInfo();
                if (!info) continue;
                auto status = info.PlaybackStatus();
                if (status == PlaybackStatus::Closed) continue;
                std::wstring id = s.SourceAppUserModelId().c_str();
                size_t slot = 0;
                for (auto const& prev : allSessions) {
                    if (prev.appId == id) slot++;
                }
                allSessions.push_back({s, std::move(id), slot, status});
            }

            if (hasPreferred) {
                bool foundPreferred = false;
                for (auto const& r : allSessions) {
                    if (r.appId == preferredAppId && r.slot == preferredSlot) {
                        chosen = r.session;
                        foundPreferred = true;
                        break;
                    }
                }
                if (!foundPreferred) {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    g_hasPreferredSession = false;
                    g_preferredAppId.clear();
                    g_preferredSlot = 0;
                }
            }

            if (!chosen) {
                // Keep the paused source even if the system's current session is
                // temporarily null or belongs to a stopped player.
                GlobalSystemMediaTransportControlsSession paused{nullptr};
                for (auto const& r : allSessions) {
                    if (r.status == PlaybackStatus::Playing) {
                        chosen = r.session;
                        break;
                    }
                    if (r.status == PlaybackStatus::Paused && (!paused || r.session == trackedSession)) {
                        paused = r.session;
                    }
                }
                if (!chosen) {
                    chosen = mgr.GetCurrentSession();
                    auto current = chosen ? chosen.GetPlaybackInfo() : nullptr;
                    if (paused && (paused == trackedSession || !current ||
                                   current.PlaybackStatus() != PlaybackStatus::Paused)) {
                        chosen = paused;
                    }
                }
            }

            // Populate switcher entries for all active (playing/paused) sessions plus the chosen one.
            for (auto const& r : allSessions) {
                bool isChosen = chosen && (r.session == chosen);
                if (isChosen || r.status == PlaybackStatus::Playing || r.status == PlaybackStatus::Paused) {
                    SessionEntry entry;
                    entry.appId = r.appId;
                    entry.slot = r.slot;
                    entry.label = PlayerName(r.appId);
                    if (r.slot > 0) entry.label += L" " + std::to_wstring(r.slot + 1);
                    entry.playing = (r.status == PlaybackStatus::Playing);
                    entry.selected = isChosen;
                    snap.sessions.push_back(std::move(entry));
                }
            }
        }
    } catch (...) {
    }

    // Re-subscribe to the active session only if it changed.
    bool sameSession = (trackedSession == chosen);
    if (!sameSession) {
        if (trackedSession) {
            try { trackedSession.PlaybackInfoChanged(playbackToken); } catch (...) {}
            try { trackedSession.MediaPropertiesChanged(propsToken); } catch (...) {}
            trackedSession.TimelinePropertiesChanged(timelineToken);
            playbackToken = {};
            propsToken = {};
            timelineToken = {};
        }
        trackedSession = chosen;
        if (trackedSession) {
            try {
                playbackToken = trackedSession.PlaybackInfoChanged(
                    [](GlobalSystemMediaTransportControlsSession const&,
                       PlaybackInfoChangedEventArgs const&) {
                        if (g_mediaEvent) SetEvent(g_mediaEvent);
                    });
                propsToken = trackedSession.MediaPropertiesChanged(
                    [](GlobalSystemMediaTransportControlsSession const&,
                       MediaPropertiesChangedEventArgs const&) {
                        if (g_mediaEvent) SetEvent(g_mediaEvent);
                    });
                timelineToken = trackedSession.TimelinePropertiesChanged([](auto const&, auto const&) {
                    if (g_timelineVisible.load() && g_mediaEvent) SetEvent(g_mediaEvent);
                });
            } catch (...) {
            }
        }
    }

    if (chosen) {
        try {
            snap.hasSession = true;
            snap.appId = chosen.SourceAppUserModelId().c_str();
            auto info = chosen.GetPlaybackInfo();
            if (info) {
                snap.status = info.PlaybackStatus();
                auto controls = info.Controls();
                snap.canShuffle = controls.IsShuffleEnabled();
                snap.canRepeat = controls.IsRepeatEnabled();
                snap.canPrevious = controls.IsPreviousEnabled();
                snap.canNext = controls.IsNextEnabled();
                if (auto shuffled = info.IsShuffleActive()) snap.shuffled = shuffled.Value();
                if (auto mode = info.AutoRepeatMode()) snap.repeat = mode.Value();
            }
            auto props = chosen.TryGetMediaPropertiesAsync().get();
            if (props) {
                snap.title = props.Title().c_str();
                snap.artist = props.Artist().c_str();
                snap.album = props.AlbumTitle().c_str();
                bool newTrack;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    newTrack = !sameSession || !g_mediaSnapshot.track || snap.title != g_mediaSnapshot.title ||
                               snap.artist != g_mediaSnapshot.artist || snap.appId != g_mediaSnapshot.appId;
                    static uint64_t nextTrack = 0;
                    snap.track = newTrack ? ++nextTrack : g_mediaSnapshot.track;
                    if (!newTrack) snap.artwork = g_mediaSnapshot.artwork;
                }
                if (!snap.artwork) {
                    try {
                        // Read the provider-owned stream on the MTA thread.
                        // Only hand a local, seekable copy to the XAML decoder.
                        namespace streams = winrt::Windows::Storage::Streams;
                        auto thumbnail = props.Thumbnail();
                        if (thumbnail) {
                            auto source = thumbnail.OpenReadAsync().get();
                            constexpr uint64_t limit = 8 * 1024 * 1024;
                            if (source && source.Size() > 0 && source.Size() <= limit) {
                                streams::InMemoryRandomAccessStream copy;
                                auto count = streams::RandomAccessStream::CopyAsync(
                                    source.GetInputStreamAt(0), copy.GetOutputStreamAt(0), source.Size()).get();
                                if (count) {
                                    copy.Seek(0);
                                    snap.artwork = copy;
                                }
                            }
                        }
                    } catch (winrt::hresult_error const& error) {
                        Wh_Log(L"Media artwork read failed: %08X", error.code().value);
                    }
                }
            }
            if (info && info.Controls().IsPlaybackPositionEnabled()) {
                auto t = chosen.GetTimelineProperties();
                auto seconds = [](auto span) { return std::chrono::duration<double>(span).count(); };
                snap.start = seconds(t.MinSeekTime());
                snap.end = seconds(t.MaxSeekTime());
                if (snap.end <= snap.start) {
                    snap.start = seconds(t.StartTime());
                    snap.end = seconds(t.EndTime());
                }
                snap.position = seconds(t.Position());
                snap.updated = t.LastUpdatedTime();
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    if (g_seekHoldTrack == snap.track && GetTickCount64() < g_seekHoldUntil) {
                        if (std::abs(snap.position - g_seekHoldPos) <= 1.5) {
                            g_seekHoldUntil = 0;
                        } else {
                            snap.position = g_seekHoldPos;
                            snap.updated = winrt::clock::now();
                        }
                    } else if (g_seekHoldTrack != snap.track) {
                        g_seekHoldUntil = 0;
                    }
                }
                if (snap.status == PlaybackStatus::Playing) {
                    auto rate = info.PlaybackRate();
                    snap.rate = rate ? rate.Value() : 1.0;
                }
            }
        } catch (...) {
        }
    }

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_mediaSnapshot = std::move(snap);
    }
    QueueUiRefresh();
}

bool FocusPlayingAppWindow(std::wstring const& rawAppId, std::wstring const& title) {
    if (rawAppId.empty() && title.empty()) {
        return false;
    }
    // Extract base token from AUMID (e.g. "Spotify.exe", "Chrome", "SpotifyAB.SpotifyMusic_...")
    std::wstring needle = rawAppId;
    size_t bang = needle.find(L'!');
    if (bang != std::wstring::npos) needle = needle.substr(0, bang);
    size_t dot = needle.find(L'.');
    if (dot != std::wstring::npos && _wcsicmp(needle.c_str() + dot, L".exe") == 0) {
        needle = needle.substr(0, dot);
    }
    size_t us = needle.find(L'_');
    if (us != std::wstring::npos) needle = needle.substr(0, us);
    std::transform(needle.begin(), needle.end(), needle.begin(), ::towlower);
    std::wstring lowTitle = title;
    std::transform(lowTitle.begin(), lowTitle.end(), lowTitle.begin(), ::towlower);

    struct MatchCtx { std::wstring needle; std::wstring lowTitle; HWND exact = nullptr; HWND titleHit = nullptr; };
    MatchCtx ctx{needle, lowTitle};

    EnumWindows([](HWND hwnd, LPARAM lp) -> BOOL {
        auto* c = reinterpret_cast<MatchCtx*>(lp);
        if (!IsWindowVisible(hwnd) || GetWindow(hwnd, GW_OWNER) != nullptr) return TRUE;
        wchar_t winTitle[256]{};
        if (GetWindowTextW(hwnd, winTitle, ARRAYSIZE(winTitle)) == 0) return TRUE;

        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid) {
            HANDLE hp = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
            if (hp) {
                wchar_t exe[MAX_PATH]{};
                DWORD len = ARRAYSIZE(exe);
                if (QueryFullProcessImageNameW(hp, 0, exe, &len)) {
                    std::wstring base = exe;
                    size_t sl = base.find_last_of(L"\\/");
                    if (sl != std::wstring::npos) base = base.substr(sl + 1);
                    size_t ex = base.rfind(L'.');
                    if (ex != std::wstring::npos) base = base.substr(0, ex);
                    std::transform(base.begin(), base.end(), base.begin(), ::towlower);
                    if (!c->needle.empty() &&
                        (c->needle.find(base) != std::wstring::npos || base.find(c->needle) != std::wstring::npos)) {
                        c->exact = hwnd;
                        CloseHandle(hp);
                        return FALSE;
                    }
                }
                CloseHandle(hp);
            }
        }
        if (!c->lowTitle.empty() && !c->titleHit) {
            std::wstring wt(winTitle);
            std::transform(wt.begin(), wt.end(), wt.begin(), ::towlower);
            if (wt.find(c->lowTitle) != std::wstring::npos) {
                c->titleHit = hwnd;
            }
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&ctx));

    HWND target = ctx.exact ? ctx.exact : ctx.titleHit;
    if (!target) return false;
    if (IsIconic(target)) ShowWindow(target, SW_RESTORE);
    SetForegroundWindow(target);
    return true;
}

// Use the intent shown on the button, even when an SMTC notification races
// the click. Some apps support separate Pause/Play but ignore Toggle.
bool SetPlayback(GlobalSystemMediaTransportControlsSession const& session, bool pause) {
    auto info = session.GetPlaybackInfo();
    if (!info) return false;
    auto desired = pause ? PlaybackStatus::Paused : PlaybackStatus::Playing;
    if (info.PlaybackStatus() == desired) return true;
    auto controls = info.Controls();
    if (pause ? controls.IsPauseEnabled() : controls.IsPlayEnabled()) {
        try {
            if (pause ? session.TryPauseAsync().get() : session.TryPlayAsync().get()) return true;
        } catch (winrt::hresult_error const&) {
            // Some providers advertise an operation they don't implement.
        }
    }
    info = session.GetPlaybackInfo();
    if (!info) return false;
    if (info.PlaybackStatus() == desired) return true;
    if (!info.Controls().IsPlayPauseToggleEnabled()) return false;
    if (pause && info.PlaybackStatus() != PlaybackStatus::Playing) return false;
    return session.TryTogglePlayPauseAsync().get();
}

void HandlePendingMediaCommand(GlobalSystemMediaTransportControlsSession const& trackedSession) {
    MediaCommand cmd = MediaCommand::None;
    bool pause = false;
    SeekRequest seek;
    std::wstring appId, title, selectAppId;
    size_t selectSlot = 0;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_pendingMediaCommand == MediaCommand::SelectSession) {
            cmd = MediaCommand::SelectSession;
            selectAppId = std::move(g_pendingSessionAppId);
            selectSlot = g_pendingSessionSlot;
            g_pendingSessionAppId.clear();
            g_pendingSessionSlot = 0;
        } else if (g_commandTrack == g_mediaSnapshot.track) {
            cmd = g_pendingMediaCommand;
        }
        pause = g_requestPause;
        g_pendingMediaCommand = MediaCommand::None;
        if (g_pendingSeek.track && g_pendingSeek.track == g_mediaSnapshot.track) seek = g_pendingSeek;
        g_pendingSeek = {};
        appId = g_mediaSnapshot.appId;
        title = g_mediaSnapshot.title;
    }
    if (cmd == MediaCommand::SelectSession) {
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            g_hasPreferredSession = true;
            g_preferredAppId = std::move(selectAppId);
            g_preferredSlot = selectSlot;
            g_seekHoldUntil = 0;
            g_seekHoldTrack = 0;
        }
        SetEvent(g_mediaEvent);
        return;
    }
    if (seek.track && trackedSession) {
        bool ok = false;
        try {
            auto ticks = std::chrono::duration_cast<TimeSpan>(std::chrono::duration<double>(seek.position));
            ok = trackedSession.TryChangePlaybackPositionAsync(ticks.count()).get();
        } catch (...) {}
        if (!ok) {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            g_seekHoldUntil = 0;
        }
        SetEvent(g_mediaEvent);
    }
    if (cmd == MediaCommand::None) {
        return;
    }
    if (cmd == MediaCommand::FocusApp) {
        FocusPlayingAppWindow(appId, title);
        return;
    }
    if (!trackedSession) return;
    try {
        switch (cmd) {
            case MediaCommand::Previous: {
                auto info = trackedSession.GetPlaybackInfo();
                if (!info || !info.Controls().IsPreviousEnabled()) break;
                trackedSession.TrySkipPreviousAsync().get();
                break;
            }
            case MediaCommand::TogglePlayPause:
                if (!SetPlayback(trackedSession, pause)) Wh_Log(L"Player rejected playback command");
                break;
            case MediaCommand::Next: {
                auto info = trackedSession.GetPlaybackInfo();
                if (!info || !info.Controls().IsNextEnabled()) break;
                trackedSession.TrySkipNextAsync().get();
                break;
            }
            case MediaCommand::Shuffle: {
                auto info = trackedSession.GetPlaybackInfo();
                if (!info || !info.Controls().IsShuffleEnabled()) break;
                auto current = info.IsShuffleActive();
                if (!trackedSession.TryChangeShuffleActiveAsync(!current || !current.Value()).get())
                    Wh_Log(L"Player rejected shuffle command");
                break;
            }
            case MediaCommand::Repeat: {
                auto info = trackedSession.GetPlaybackInfo();
                if (!info || !info.Controls().IsRepeatEnabled()) break;
                auto current = info.AutoRepeatMode();
                auto next = NextRepeatMode(current ? current.Value() : RepeatMode::None);
                if (!trackedSession.TryChangeAutoRepeatModeAsync(next).get())
                    Wh_Log(L"Player rejected repeat command");
                break;
            }
            default: break;
        }
    } catch (...) {
        Wh_Log(L"Media transport failed: %08X", winrt::to_hresult());
    }
    SetEvent(g_mediaEvent);
}

void RefreshTimelineOnly(GlobalSystemMediaTransportControlsSession const& session) {
    if (!session || !g_timelineVisible.load()) return;
    try {
        auto info = session.GetPlaybackInfo();
        if (!info || !info.Controls().IsPlaybackPositionEnabled()) return;
        auto t = session.GetTimelineProperties();
        auto seconds = [](auto span) { return std::chrono::duration<double>(span).count(); };
        double start = seconds(t.MinSeekTime());
        double end = seconds(t.MaxSeekTime());
        if (end <= start) {
            start = seconds(t.StartTime());
            end = seconds(t.EndTime());
        }
        double pos = seconds(t.Position());
        auto updated = t.LastUpdatedTime();
        bool changed = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (!g_mediaSnapshot.hasSession) return;
            if (g_seekHoldTrack == g_mediaSnapshot.track && GetTickCount64() < g_seekHoldUntil) {
                if (std::abs(pos - g_seekHoldPos) <= 1.5) {
                    g_seekHoldUntil = 0;
                } else {
                    return;
                }
            }
            if (std::abs(g_mediaSnapshot.position - pos) >= 0.25 ||
                std::abs(g_mediaSnapshot.start - start) >= 0.25 ||
                std::abs(g_mediaSnapshot.end - end) >= 0.25) {
                g_mediaSnapshot.start = start;
                g_mediaSnapshot.end = end;
                g_mediaSnapshot.position = pos;
                g_mediaSnapshot.updated = updated;
                changed = true;
            }
        }
        if (changed) QueueUiRefresh();
    } catch (...) {
    }
}

// Called on the MTA worker only. This reads one output level, never samples.
void ReadOutputLevel(winrt::com_ptr<IAudioMeterInformation>& meter) {
    float peak = 0;
    if (!g_timelineVisible.load()) {
        meter = nullptr;
    } else {
        if (!meter) {
            winrt::com_ptr<IMMDeviceEnumerator> devices;
            winrt::com_ptr<IMMDevice> endpoint;
            if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_INPROC_SERVER,
                                           __uuidof(IMMDeviceEnumerator), devices.put_void())) &&
                SUCCEEDED(devices->GetDefaultAudioEndpoint(eRender, eMultimedia, endpoint.put()))) {
                endpoint->Activate(__uuidof(IAudioMeterInformation), CLSCTX_ALL, nullptr, meter.put_void());
            }
        }
        if (meter && FAILED(meter->GetPeakValue(&peak))) meter = nullptr;
    }
    g_outputPeak.store(std::clamp(peak, 0.0f, 1.0f));
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID param);
bool RunOnTaskbarThread(HWND taskbarWnd, RunFromWindowThreadProc_t proc, PVOID param);
void WINAPI AttachProc(PVOID param);

DWORD WINAPI BackgroundWorkerProc(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};
    GlobalSystemMediaTransportControlsSession trackedSession{nullptr};
    winrt::event_token currentSessionToken{};
    winrt::event_token sessionsChangedToken{};
    winrt::event_token playbackToken{};
    winrt::event_token propsToken{};
    winrt::event_token timelineToken{};

    try {
        mgr = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
        if (mgr) {
            currentSessionToken = mgr.CurrentSessionChanged(
                [](GlobalSystemMediaTransportControlsSessionManager const&,
                   CurrentSessionChangedEventArgs const&) {
                    if (g_mediaEvent) SetEvent(g_mediaEvent);
                });
            sessionsChangedToken = mgr.SessionsChanged(
                [](GlobalSystemMediaTransportControlsSessionManager const&,
                   SessionsChangedEventArgs const&) {
                    if (g_mediaEvent) SetEvent(g_mediaEvent);
                });
        }
    } catch (...) {
        Wh_Log(L"SMTC initialization failed");
    }

    // Initial event-driven state population.
    UpdateMediaSnapshotFromManager(mgr, trackedSession, playbackToken, propsToken, timelineToken);

    ULONGLONG lastWeatherFetchTick = 0;
    auto doWeatherFetch = [&] {
        Settings cfg = SnapshotSettings();
        if (!cfg.showWeather) {
            lastWeatherFetchTick = GetTickCount64();
            return;
        }
        WeatherSnapshot snap = FetchWeather(cfg);
        if (!g_unloading.load()) {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            g_weatherSnapshot = std::move(snap);
            QueueUiRefresh();
        }
        lastWeatherFetchTick = GetTickCount64();
    };

    doWeatherFetch();

    // Bounded startup attach retries (stops permanently once attached -> 0% idle CPU).
    constexpr int kMaxAttachAttempts = 12;
    int attachAttempts = 0;
    auto tryAttachIfNeeded = [&]() -> bool {
        if (g_attached.load() || g_unloading.load()) {
            return true;
        }
        HWND taskbarWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (taskbarWnd) {
            RunOnTaskbarThread(taskbarWnd, AttachProc, taskbarWnd);
            RunOnTaskbarThread(taskbarWnd, InstallSearchHookOnUiThread, nullptr);
        }
        attachAttempts++;
        return g_attached.load();
    };
    tryAttachIfNeeded();

    winrt::com_ptr<IAudioMeterInformation> meter;
    HANDLE events[] = {g_stopEvent, g_commandEvent, g_mediaEvent, g_weatherEvent, g_levelEvent};
    ULONGLONG lastTimelinePoll = 0;

    while (!g_unloading.load()) {
        Settings cfg = SnapshotSettings();
        DWORD intervalMs = static_cast<DWORD>(cfg.weatherIntervalMinutes) * 60u * 1000u;
        ULONGLONG elapsed = GetTickCount64() - lastWeatherFetchTick;
        DWORD waitMs = elapsed >= intervalMs ? 0 : static_cast<DWORD>(intervalMs - elapsed);

        if (g_timelineVisible.load() && waitMs > 400u) {
            waitMs = 400u;
        }
        if (!g_attached.load() && attachAttempts < kMaxAttachAttempts) {
            DWORD retryMs = attachAttempts < 4 ? 300u : 1000u;
            if (retryMs < waitMs) {
                waitMs = retryMs;
            }
        }

        DWORD res = WaitForMultipleObjects(ARRAYSIZE(events), events, FALSE, waitMs);
        if (res == WAIT_OBJECT_0 || g_unloading.load()) {
            break;
        }
        if (res == WAIT_OBJECT_0 + 1) {
            HandlePendingMediaCommand(trackedSession);
        } else if (res == WAIT_OBJECT_0 + 2) {
            UpdateMediaSnapshotFromManager(mgr, trackedSession, playbackToken, propsToken, timelineToken);
        } else if (res == WAIT_OBJECT_0 + 3) {
            doWeatherFetch();
        } else if (res == WAIT_OBJECT_0 + 4) {
            ReadOutputLevel(meter);
        } else if (res == WAIT_TIMEOUT) {
            if (!g_attached.load() && attachAttempts < kMaxAttachAttempts) {
                tryAttachIfNeeded();
            }
            if (g_timelineVisible.load() && GetTickCount64() - lastTimelinePoll >= 350) {
                lastTimelinePoll = GetTickCount64();
                RefreshTimelineOnly(trackedSession);
            }
            if (GetTickCount64() - lastWeatherFetchTick >= intervalMs) {
                doWeatherFetch();
            }
        }
    }

    meter = nullptr;
    // Revoke all SMTC tokens cleanly before apartment teardown.
    if (trackedSession) {
        try { trackedSession.PlaybackInfoChanged(playbackToken); } catch (...) {}
        try { trackedSession.MediaPropertiesChanged(propsToken); } catch (...) {}
        trackedSession.TimelinePropertiesChanged(timelineToken);
        trackedSession = nullptr;
    }
    if (mgr) {
        try { mgr.CurrentSessionChanged(currentSessionToken); } catch (...) {}
        try { mgr.SessionsChanged(sessionsChangedToken); } catch (...) {}
        mgr = nullptr;
    }

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_mediaSnapshot = {};
    }
    winrt::uninit_apartment();
    return 0;
}

// --- Taskbar Thread Attach Helper -------------------------------------------

bool RunOnTaskbarThread(HWND taskbarWnd, RunFromWindowThreadProc_t proc, PVOID param) {
    DWORD tid = GetWindowThreadProcessId(taskbarWnd, nullptr);
    if (!tid) {
        return false;
    }
    if (tid == GetCurrentThreadId()) {
        proc(param);
        return true;
    }
    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                auto cwp = reinterpret_cast<CWPSTRUCT const*>(lParam);
                if (cwp->message == kWmAttachTaskbar && cwp->wParam == 0x01ED54E1) {
                    auto pair = reinterpret_cast<std::pair<RunFromWindowThreadProc_t, PVOID>*>(
                        cwp->lParam);
                    pair->first(pair->second);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, tid);
    if (!hook) {
        return false;
    }
    std::pair<RunFromWindowThreadProc_t, PVOID> pair{proc, param};
    DWORD_PTR result = 0;
    SendMessageTimeoutW(taskbarWnd, kWmAttachTaskbar, 0x01ED54E1,
                        reinterpret_cast<LPARAM>(&pair),
                        SMTO_ABORTIFHUNG | SMTO_NORMAL, 3000, &result);
    UnhookWindowsHookEx(hook);
    return true;
}

void WINAPI AttachProc(PVOID param) {
    TryAttachOnUiThread(reinterpret_cast<HWND>(param));
    // Also trigger search hook install (safe to call repeatedly).
}

void WINAPI DetachProc(PVOID) {
    RemoveWidgetOnUiThread();
}

bool IsCursorAtBottomEdge() {
    POINT pt{};
    if (!GetCursorPos(&pt)) {
        return false;
    }
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(mon, &mi)) {
        return false;
    }
    return pt.y >= mi.rcMonitor.bottom - 4;
}

bool IsStartOrSearchForeground() {
    HWND fg = GetForegroundWindow();
    if (!fg) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (!pid) {
        return false;
    }
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) {
        return false;
    }
    WCHAR path[MAX_PATH]{};
    DWORD len = ARRAYSIZE(path);
    bool match = false;
    if (QueryFullProcessImageNameW(h, 0, path, &len)) {
        const WCHAR* file = wcsrchr(path, L'\\');
        const WCHAR* name = file ? (file + 1) : path;
        match = (_wcsicmp(name, L"StartMenuExperienceHost.exe") == 0 ||
                 _wcsicmp(name, L"SearchHost.exe") == 0 ||
                 _wcsicmp(name, L"SearchApp.exe") == 0);
    }
    CloseHandle(h);
    return match;
}

void WINAPI TrayUI_Unhide_Hook(void* pThis, int trayUnhideFlags, int unhideRequest) {
    Settings cfg = SnapshotSettings();
    if (cfg.keepTaskbarHiddenOnStart && !IsCursorAtBottomEdge()) {
        bool winKeyDown = ((GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) & 0x8000) != 0;
        if (winKeyDown || IsStartOrSearchForeground()) {
            return;
        }
    }
    TrayUI_Unhide_Original(pThis, trayUnhideFlags, unhideRequest);
}

void WINAPI TrayUI_StartTaskbar_Hook(void* pThis) {
    TrayUI_StartTaskbar_Original(pThis);
    if (g_unloading.load()) {
        return;
    }
    HWND taskbarWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (taskbarWnd) {
        TryAttachOnUiThread(taskbarWnd);
        InstallSearchHookOnUiThread(nullptr);
    }
}

BOOL WINAPI PermitAutoHide_Hook(void* self) {
    // Otherwise Explorer moves the flyout down a full taskbar height as
    // the pointer crosses into the card, moving the slider under the user.
    if (g_cardVisible.load() && !g_unloading.load()) return FALSE;
    return PermitAutoHide_Original(self);
}

bool HookTaskbarSymbols() {
    HMODULE taskbarDll =
        LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!taskbarDll) {
        return false;
    }
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(public: virtual int __cdecl CTaskListWnd::PermitAutoHide(void))"},
         &PermitAutoHide_Original, PermitAutoHide_Hook, true},
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CSecondaryTaskBand_ITaskListWndSite_vftable, nullptr, true},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
         &CSecondaryTaskBand_GetTaskbarHost_Original, nullptr, true},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &CTaskBand_GetTaskbarHost_Original},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
         &TaskbarHost_FrameHeight_Original},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
         &Std_Ref_Decref_Original},
        {{LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))"},
         &TrayUI_StartTaskbar_Original, TrayUI_StartTaskbar_Hook},
        {{LR"(public: virtual void __cdecl TrayUI::Unhide(enum TrayCommon::TrayUnhideFlags,enum TrayCommon::UnhideRequest))"},
         &TrayUI_Unhide_Original, TrayUI_Unhide_Hook, true},
    };
    return WindhawkUtils::HookSymbols(taskbarDll, hooks, ARRAYSIZE(hooks));
}

}  // namespace

// --- Cursor Auto-Hide (zero hook, zero window, fail-safe GetCursorPos wake) --

constexpr int kSystemCursorIds[] = {
    32512,  // OCR_NORMAL
    32513,  // OCR_IBEAM
    32514,  // OCR_WAIT
    32515,  // OCR_CROSS
    32516,  // OCR_UP
    32642,  // OCR_SIZENWSE
    32643,  // OCR_SIZENESW
    32644,  // OCR_SIZEWE
    32645,  // OCR_SIZENS
    32646,  // OCR_SIZEALL
    32648,  // OCR_NO
    32649,  // OCR_HAND
    32650,  // OCR_APPSTARTING
    32651,  // OCR_HELP
};

void HideSystemCursors() {
    Wh_SetIntValue(L"cursorsModified", 1);
    BYTE andMask[128];
    for (BYTE& b : andMask) {
        b = 0xFF;
    }
    BYTE xorMask[128] = {};
    HCURSOR blank = CreateCursor(GetModuleHandleW(nullptr), 0, 0, 32, 32,
                                 andMask, xorMask);
    if (!blank) {
        Wh_SetIntValue(L"cursorsModified", 0);
        return;
    }
    for (int id : kSystemCursorIds) {
        HCURSOR copy = static_cast<HCURSOR>(
            CopyImage(blank, IMAGE_CURSOR, 0, 0, LR_DEFAULTSIZE));
        if (copy && !SetSystemCursor(copy, id)) {
            DestroyCursor(copy);
        }
    }
    DestroyCursor(blank);
    g_cursorsHidden.store(true);
}

void RestoreSystemCursors() {
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
    g_cursorsHidden.store(false);
    Wh_SetIntValue(L"cursorsModified", 0);
}

bool AnyMouseButtonDown() {
    return ((GetAsyncKeyState(VK_LBUTTON) |
             GetAsyncKeyState(VK_RBUTTON) |
             GetAsyncKeyState(VK_MBUTTON) |
             GetAsyncKeyState(VK_XBUTTON1) |
             GetAsyncKeyState(VK_XBUTTON2)) & 0x8000) != 0;
}

DWORD WINAPI CursorAutoHideProc(LPVOID) {
    HANDLE waits[2] = {g_stopEvent, g_cursorEvent};
    POINT hiddenPt{};
    DWORD hiddenInputTick = 0;

    while (!g_unloading.load()) {
        Settings cfg = SnapshotSettings();
        if (!cfg.cursorAutoHide) {
            if (g_cursorsHidden.load() || Wh_GetIntValue(L"cursorsModified", 0)) {
                RestoreSystemCursors();
            }
            DWORD wr = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
            if (wr == WAIT_OBJECT_0) {
                break;
            }
            continue;
        }

        if (g_cursorsHidden.load()) {
            // Only while hidden: lightweight 50 ms check with zero hooks or message queues.
            DWORD wr = WaitForMultipleObjects(2, waits, FALSE, 50);
            if (wr == WAIT_OBJECT_0) {
                break;
            }
            POINT curPt{};
            LASTINPUTINFO lii{};
            lii.cbSize = sizeof(lii);
            bool moved = GetCursorPos(&curPt) &&
                         (curPt.x != hiddenPt.x || curPt.y != hiddenPt.y);
            bool clicked = AnyMouseButtonDown();
            bool inputChanged = GetLastInputInfo(&lii) &&
                                (lii.dwTime != hiddenInputTick);
            if (moved || clicked || inputChanged) {
                RestoreSystemCursors();
            }
            continue;
        }

        // Visible: zero polling; sleep until idle timeout could elapse.
        DWORD idleMs = static_cast<DWORD>(cfg.cursorIdleSeconds) * 1000u;
        LASTINPUTINFO lii{};
        lii.cbSize = sizeof(lii);
        DWORD elapsed = 0;
        if (GetLastInputInfo(&lii)) {
            elapsed = GetTickCount() - lii.dwTime;
        }
        if (elapsed >= idleMs) {
            if (!AnyMouseButtonDown() && GetCursorPos(&hiddenPt)) {
                hiddenInputTick = lii.dwTime;
                HideSystemCursors();
                continue;
            }
            DWORD wr = WaitForMultipleObjects(2, waits, FALSE, 1000);
            if (wr == WAIT_OBJECT_0) {
                break;
            }
            continue;
        }

        DWORD sleepMs = idleMs - elapsed;
        DWORD wr = WaitForMultipleObjects(2, waits, FALSE, sleepMs);
        if (wr == WAIT_OBJECT_0) {
            break;
        }
    }

    if (g_cursorsHidden.load() || Wh_GetIntValue(L"cursorsModified", 0)) {
        RestoreSystemCursors();
    }
    return 0;
}

// --- Merged Start Menu & Search Glass Motion Module -------------------------

namespace start_motion {

bool g_isSearchHost = false;
std::atomic<bool> g_enableMotion{true};
std::atomic<bool> g_showRecent{false};
std::atomic<int> g_barHeight{56};
std::atomic<int> g_barRadius{18};
std::atomic<bool> g_unloading{false};
std::atomic<HWND> g_searchWindow{nullptr};
UINT g_refreshMsg = 0, g_detachMsg = 0;
constexpr UINT_PTR kRetryTimer = 0x53474D31;
int g_retries = 0;
HWINEVENTHOOK g_searchShowHook = nullptr;

struct SearchView {
    FrameworkElement root{nullptr}, field{nullptr}, results{nullptr};
    winrt::Windows::UI::Composition::CompositionClip original{nullptr};
    winrt::Windows::UI::Composition::CompositionClip appliedClip{nullptr};
    float clippedWidth = 0.0f;
    float clippedHeight = 0.0f;
    float clippedRadius = 0.0f;
    winrt::event_token changed{}, unloaded{};
    bool clipped = false;
    bool rich = false;
    bool hitTest = true;
};
[[clang::no_destroy]] SearchView g_search;

void SyncSettings(Settings const& cfg) {
    g_enableMotion.store(cfg.enableStartMotion);
    g_showRecent.store(cfg.showStartRecent);
    g_barHeight.store(cfg.compactBarHeight);
    g_barRadius.store(cfg.compactBarRadius);
}

FrameworkElement Find(FrameworkElement const& node, PCWSTR name, int depth = 0) {
    if (!node || depth > 30) return nullptr;
    if (node.Name() == name) return node;
    int count = Media::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(node, i).try_as<FrameworkElement>();
        if (auto result = Find(child, name, depth + 1)) return result;
    }
    return nullptr;
}

void UpdateSearch() noexcept {
    try {
        if (!g_search.root || !g_search.field) return;
        winrt::hstring text;
        if (g_search.rich) {
            g_search.field.as<Controls::RichEditBox>().Document().GetText(
                winrt::Windows::UI::Text::TextGetOptions::None, text);
        } else {
            text = g_search.field.as<Controls::TextBox>().Text();
        }
        bool compact = !g_unloading && !g_showRecent &&
                       std::wstring_view(text).find_first_not_of(L" \t\r\n\u200B") == std::wstring_view::npos;
        float width = static_cast<float>(g_search.root.ActualWidth());
        float height = static_cast<float>(g_barHeight.load());
        float radius = static_cast<float>(g_barRadius.load());
        auto visual = Hosting::ElementCompositionPreview::GetElementVisual(g_search.root);
        if (compact == g_search.clipped) {
            if (!compact) return;
            if (width > 0 && std::abs(g_search.clippedWidth - width) < 0.5f &&
                std::abs(g_search.clippedHeight - height) < 0.5f &&
                std::abs(g_search.clippedRadius - radius) < 0.5f &&
                visual.Clip() == g_search.appliedClip) {
                return;
            }
        }
        if (compact) {
            if (width <= 0) return;
            auto compositor = visual.Compositor();
            auto rect = compositor.CreateRoundedRectangleGeometry();
            rect.Size({width, height});
            rect.CornerRadius({radius, radius});
            if (!g_search.clipped) {
                g_search.original = visual.Clip();
                if (g_search.results) {
                    g_search.hitTest = g_search.results.IsHitTestVisible();
                    g_search.results.IsHitTestVisible(false);
                }
            }
            auto clip = compositor.CreateGeometricClip(rect);
            visual.Clip(clip);
            g_search.appliedClip = clip;
            g_search.clippedWidth = width;
            g_search.clippedHeight = height;
            g_search.clippedRadius = radius;
        } else {
            visual.Clip(g_search.original);
            g_search.appliedClip = nullptr;
            g_search.clippedWidth = 0.0f;
            g_search.clippedHeight = 0.0f;
            g_search.clippedRadius = 0.0f;
            if (g_search.results) g_search.results.IsHitTestVisible(g_search.hitTest);
        }
        g_search.clipped = compact;
    } catch (...) {
        Wh_Log(L"Search layout unavailable: %08X", winrt::to_hresult());
    }
}

void DetachSearch() noexcept {
    try {
        if (g_search.field) {
            if (g_search.rich) g_search.field.as<Controls::RichEditBox>().TextChanged(g_search.changed);
            else g_search.field.as<Controls::TextBox>().TextChanged(g_search.changed);
            g_search.field.Unloaded(g_search.unloaded);
        }
        if (g_search.clipped) {
            Hosting::ElementCompositionPreview::GetElementVisual(g_search.root).Clip(g_search.original);
            if (g_search.results) g_search.results.IsHitTestVisible(g_search.hitTest);
        }
    } catch (...) {}
    g_search = {};
}

void AttachSearch(HWND hwnd) noexcept {
    KillTimer(hwnd, kRetryTimer);
    if (g_unloading) return;
    if (g_search.field) {
        UpdateSearch();
        return;
    }
    try {
        auto window = Window::Current();
        auto content = window && window.Content() ? window.Content().try_as<FrameworkElement>() : nullptr;
        auto results = Find(content, L"WebViewGrid");
        auto field = Find(content, L"SearchTextBox");
        auto root = results;
        while (root && root.Name() != L"RootGrid")
            root = Media::VisualTreeHelper::GetParent(root).try_as<FrameworkElement>();
        if (root && root.ActualWidth() > 0 && field &&
            (field.try_as<Controls::TextBox>() || field.try_as<Controls::RichEditBox>())) {
            g_search.root = root;
            g_search.field = field;
            g_search.results = results;
            auto changed = [](auto const&, auto const&) { UpdateSearch(); };
            if (auto rich = field.try_as<Controls::RichEditBox>()) {
                g_search.rich = true;
                g_search.changed = rich.TextChanged(changed);
            } else {
                g_search.changed = field.as<Controls::TextBox>().TextChanged(changed);
            }
            g_search.unloaded = field.Unloaded([](auto const&, auto const&) { DetachSearch(); });
            UpdateSearch();
            return;
        }
    } catch (...) { DetachSearch(); }
    if (++g_retries < 60) SetTimer(hwnd, kRetryTimer, 100, nullptr);
}

LRESULT CALLBACK SearchProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg == g_detachMsg || msg == WM_NCDESTROY) {
        KillTimer(hwnd, kRetryTimer);
        DetachSearch();
        if (msg == g_detachMsg) return 0;
        g_searchWindow = nullptr;
    } else if (msg == g_refreshMsg || (msg == WM_TIMER && wp == kRetryTimer)) {
        if (msg == g_refreshMsg) g_retries = 0;
        AttachSearch(hwnd);
        return 0;
    } else if ((msg == WM_SHOWWINDOW && wp) || (msg == WM_ACTIVATE && LOWORD(wp) != WA_INACTIVE)) {
        PostMessage(hwnd, g_refreshMsg, 0, 0);
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

void WatchSearch(HWND hwnd) {
    if (!hwnd || g_searchWindow || g_unloading) return;
    WCHAR cls[80]{};
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId() || !GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) ||
        wcscmp(cls, L"Windows.UI.Core.CoreWindow")) return;
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, SearchProc, 0)) {
        g_searchWindow = hwnd;
        PostMessage(hwnd, g_refreshMsg, 0, 0);
    }
}

decltype(&CreateWindowExW) g_createWindow = nullptr;
HWND WINAPI OnCreateWindow(DWORD ex, PCWSTR cls, PCWSTR name, DWORD style, int x, int y,
                           int w, int h, HWND parent, HMENU menu, HINSTANCE instance, LPVOID arg) {
    auto hwnd = g_createWindow(ex, cls, name, style, x, y, w, h, parent, menu, instance, arg);
    if (!(style & WS_CHILD)) WatchSearch(hwnd);
    return hwnd;
}

FrameworkElement Child(FrameworkElement const& parent, PCWSTR name) {
    if (parent) {
        int count = Media::VisualTreeHelper::GetChildrenCount(parent);
        for (int i = 0; i < count; ++i) {
            auto child = Media::VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
            if (child && child.Name() == name) return child;
        }
    }
    return nullptr;
}

void FadeMenu(bool opening) noexcept {
    if (!g_enableMotion.load()) return;
    try {
        auto window = Window::Current();
        if (!window || !window.Content()) return;
        auto root = window.Content().try_as<FrameworkElement>();
        auto frame = Child(root, L"FrameRoot");
        auto slide = Child(frame, L"AnimationRoot");
        auto menu = Child(slide, L"MainMenu");
        if (!menu || std::abs(menu.Height() - g_barHeight.load()) > 1.0) return;
        auto target = Hosting::ElementCompositionPreview::GetElementVisual(menu);
        auto compositor = target.Compositor();
        auto fade = compositor.CreateScalarKeyFrameAnimation();
        auto linear = compositor.CreateLinearEasingFunction();
        if (opening) {
            fade.Duration(std::chrono::milliseconds(170));
            fade.InsertKeyFrame(0, 0);
            fade.InsertKeyFrame(0.36f, 0);
            fade.InsertKeyFrame(1, 1, linear);
        } else {
            fade.Duration(std::chrono::milliseconds(500));
            fade.InsertKeyFrame(0, 1);
            fade.InsertKeyFrame(0.18f, 0, linear);
            fade.InsertKeyFrame(0.999f, 0);
            fade.InsertKeyFrame(1, 1);
        }
        target.StartAnimation(L"Opacity", fade);
    } catch (...) {
        Wh_Log(L"Start motion unavailable: %08X", winrt::to_hresult());
    }
}

using Dismiss = void (*)(void*, int, int, UINT64, const void*, int);
using Entrance = void (*)(void*, int, UINT64, const void*, int);
std::atomic<bool> g_installed{false};
Dismiss g_dismiss[2]{};
Entrance g_entrance[2]{};

template<int I>
void Close(void* self, int animation, int method, UINT64 stamp, const void* gesture, int edge) {
    FadeMenu(false);
    g_dismiss[I](self, animation, method, stamp, gesture, edge);
}

template<int I>
void Open(void* self, int method, UINT64 stamp, const void* gesture, int edge) {
    FadeMenu(true);
    g_entrance[I](self, method, stamp, gesture, edge);
}

bool InstallMotion(HMODULE startMenu) {
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{L"private: void __cdecl winrt::StartMenu::implementation::StartBlendedFlexFrame::PlayDismissAnimation(enum winrt::StartMenu::implementation::DockedAnimationTypes::AnimationType,enum winrt::StartMenu::implementation::DockedAnimationTypes::IMMERSIVELAUNCHERDISMISSMETHOD,unsigned __int64,struct winrt::WindowsUdk::UI::Input::GestureAnimationData const &,enum winrt::StartMenu::implementation::DockedAnimationTypes::TaskbarEdge)"},
         &g_dismiss[0], Close<0>, false},
        {{L"private: void __cdecl winrt::StartMenu::implementation::StartBlendedFlexFrame::PlayDismissAnimation_CP3_0625(enum winrt::StartMenu::implementation::DockedAnimationTypes::AnimationType,enum winrt::StartMenu::implementation::DockedAnimationTypes::IMMERSIVELAUNCHERDISMISSMETHOD,unsigned __int64,struct winrt::WindowsUdk::UI::Input::GestureAnimationData const &,enum winrt::StartMenu::implementation::DockedAnimationTypes::TaskbarEdge)"},
         &g_dismiss[1], Close<1>, true},
        {{L"private: void __cdecl winrt::StartMenu::implementation::StartBlendedFlexFrame::PlayEntranceAnimation_CP3_0625(enum winrt::StartMenu::implementation::DockedAnimationTypes::IMMERSIVELAUNCHERSHOWMETHOD,unsigned __int64,struct winrt::WindowsUdk::UI::Input::GestureAnimationData const &,enum winrt::StartMenu::implementation::DockedAnimationTypes::TaskbarEdge)"},
         &g_entrance[1], Open<1>, true},
        {{L"private: void __cdecl winrt::StartMenu::implementation::StartBlendedFlexFrame::PlayEntranceAnimation(enum winrt::StartMenu::implementation::DockedAnimationTypes::IMMERSIVELAUNCHERSHOWMETHOD,unsigned __int64,struct winrt::WindowsUdk::UI::Input::GestureAnimationData const &,enum winrt::StartMenu::implementation::DockedAnimationTypes::TaskbarEdge)"},
         &g_entrance[0], Open<0>, false},
    };
    return WindhawkUtils::HookSymbols(startMenu, hooks, ARRAYSIZE(hooks));
}

void InstallWhenReady(HMODULE module) {
    if (module && !g_installed.load() && module == GetModuleHandleW(L"StartMenu.dll") &&
        !g_installed.exchange(true)) {
        if (InstallMotion(module)) {
            Wh_ApplyHookOperations();
        } else {
            Wh_Log(L"Start animation symbols unavailable, keeping native motion");
        }
    }
}

decltype(&LoadLibraryExW) g_loadLibrary = nullptr;
HMODULE WINAPI OnLibraryLoaded(PCWSTR path, HANDLE file, DWORD flags) {
    auto module = g_loadLibrary(path, file, flags);
    if (!g_installed.load()) InstallWhenReady(module);
    return module;
}

void CALLBACK OnSearchShow(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject, LONG idChild,
                           DWORD, DWORD) {
    if (idObject == OBJID_WINDOW && idChild == CHILDID_SELF && hwnd) {
        WatchSearch(hwnd);
        if (hwnd == g_searchWindow.load()) PostMessage(hwnd, g_refreshMsg, 0, 0);
    }
}

BOOL Init(bool searchHost) {
    g_isSearchHost = searchHost;
    g_unloading = false;
    SyncSettings(SnapshotSettings());
    if (g_isSearchHost) {
        g_refreshMsg = RegisterWindowMessageW(L"OledShell.SearchRefresh");
        g_detachMsg = RegisterWindowMessageW(L"OledShell.SearchDetach");
        return WindhawkUtils::SetFunctionHook(CreateWindowExW, OnCreateWindow, &g_createWindow);
    }
    if (auto module = GetModuleHandleW(L"StartMenu.dll")) {
        g_installed = true;
        return InstallMotion(module);
    }
    auto base = GetModuleHandleW(L"kernelbase.dll");
    if (!base) return FALSE;
    auto loader = reinterpret_cast<decltype(&LoadLibraryExW)>(
        GetProcAddress(base, "LoadLibraryExW"));
    return loader && WindhawkUtils::SetFunctionHook(loader, OnLibraryLoaded, &g_loadLibrary);
}

void AfterInit() {
    if (g_isSearchHost) {
        g_searchShowHook = SetWinEventHook(
            EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr, OnSearchShow,
            GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
        EnumWindows([](HWND hwnd, LPARAM) -> BOOL {
            WatchSearch(hwnd);
            return !g_searchWindow;
        }, 0);
        return;
    }
    InstallWhenReady(GetModuleHandleW(L"StartMenu.dll"));
}

void OnSettingsChanged() {
    SyncSettings(SnapshotSettings());
    if (auto hwnd = g_searchWindow.load()) PostMessage(hwnd, g_refreshMsg, 0, 0);
}

void Uninit() {
    g_unloading = true;
    if (g_searchShowHook) {
        UnhookWinEvent(g_searchShowHook);
        g_searchShowHook = nullptr;
    }
    if (auto hwnd = g_searchWindow.load()) {
        SendMessage(hwnd, g_detachMsg, 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, SearchProc);
    }
}

}  // namespace start_motion

ProcessRole DetectProcessRole() {
    WCHAR path[MAX_PATH]{};
    if (!GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) return ProcessRole::Other;
    const WCHAR* file = wcsrchr(path, L'\\');
    const WCHAR* name = file ? (file + 1) : path;
    if (_wcsicmp(name, L"explorer.exe") == 0) return ProcessRole::Explorer;
    if (_wcsicmp(name, L"StartMenuExperienceHost.exe") == 0) return ProcessRole::StartMenu;
    if (_wcsicmp(name, L"SearchHost.exe") == 0) return ProcessRole::SearchHost;
    return ProcessRole::Other;
}

// --- Windhawk Lifecycle -----------------------------------------------------

BOOL Wh_ModInit() {
    LoadSettings();
    g_processRole = DetectProcessRole();

    if (g_processRole == ProcessRole::StartMenu) {
        return start_motion::Init(false);
    }
    if (g_processRole == ProcessRole::SearchHost) {
        return start_motion::Init(true);
    }
    if (g_processRole != ProcessRole::Explorer || !IsCurrentProcessShellHost()) {
        Wh_Log(L"Skipping non-shell process");
        return FALSE;
    }

    g_unloading.store(false);
    g_attached.store(false);
    if (Wh_GetIntValue(L"cursorsModified", 0)) {
        RestoreSystemCursors();
    }

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_mediaEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_weatherEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_commandEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_levelEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_cursorEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_mediaEvent || !g_weatherEvent || !g_commandEvent ||
        !g_cursorEvent || !g_levelEvent) {
        Wh_Log(L"Failed to create events");
        return FALSE;
    }

    if (!HookTaskbarSymbols()) {
        Wh_Log(L"HookTaskbarSymbols failed");
        return FALSE;
    }

    g_workerThread = CreateThread(nullptr, 0, BackgroundWorkerProc, nullptr, 0, nullptr);
    if (!g_workerThread) {
        Wh_Log(L"Failed to create background worker thread");
        return FALSE;
    }

    g_cursorThread = CreateThread(nullptr, 0, CursorAutoHideProc, nullptr, 0, nullptr);

    Wh_Log(L"oled-shell initialized");
    return TRUE;
}

bool IsSearchHostPid(DWORD pid) {
    if (!pid) {
        return false;
    }
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) {
        return false;
    }
    WCHAR path[MAX_PATH]{};
    DWORD len = ARRAYSIZE(path);
    bool isSearch = false;
    if (QueryFullProcessImageNameW(h, 0, path, &len)) {
        const WCHAR* file = wcsrchr(path, L'\\');
        const WCHAR* name = file ? (file + 1) : path;
        isSearch = (_wcsicmp(name, L"SearchHost.exe") == 0 ||
                    _wcsicmp(name, L"SearchApp.exe") == 0);
    }
    CloseHandle(h);
    return isSearch;
}

void RepositionSearchHostIfNeeded(HWND hwnd);

void CALLBACK SearchLocationHookProc(HWINEVENTHOOK, DWORD, HWND hwnd,
                                     LONG idObject, LONG, DWORD, DWORD) {
    if (idObject == OBJID_WINDOW && hwnd && !g_unloading.load()) {
        RepositionSearchHostIfNeeded(hwnd);
    }
}

void EnsureSearchLocationHook(DWORD pid) {
    if (g_unloading.load() || !pid) {
        return;
    }
    if (g_searchLocHook && g_searchHookPid == pid) {
        return;
    }
    if (g_searchLocHook) {
        UnhookWinEvent(g_searchLocHook);
        g_searchLocHook = nullptr;
        g_searchHookPid = 0;
    }
    // Scoped strictly to SearchHost PID: zero overhead for all other processes.
    g_searchLocHook = SetWinEventHook(
        EVENT_OBJECT_SHOW, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
        SearchLocationHookProc, pid, 0, WINEVENT_OUTOFCONTEXT);
    if (g_searchLocHook) {
        g_searchHookPid = pid;
    }
}

void RepositionSearchHostIfNeeded(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || g_unloading.load()) {
        return;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!IsSearchHostPid(pid)) {
        return;
    }
    EnsureSearchLocationHook(pid);
    WCHAR cls[64]{};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) ||
        wcscmp(cls, L"Windows.UI.Core.CoreWindow") != 0) {
        return;
    }
    RECT r{};
    if (!GetWindowRect(hwnd, &r)) {
        return;
    }
    int w = r.right - r.left;
    int hgt = r.bottom - r.top;
    HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(mon, &mi)) {
        return;
    }
    int monW = mi.rcMonitor.right - mi.rcMonitor.left;
    int monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
    // Skip full-screen uninitialized CoreWindows; only shift the popup-sized window.
    if (w <= 0 || hgt <= 0 || (w >= monW && hgt >= monH)) {
        return;
    }
    int targetX = mi.rcMonitor.left + (monW - w) / 2;
    int targetY = mi.rcMonitor.top + static_cast<int>(monH * 0.2125);  // 340 on 1600p -> +60 effective = 400 (25%)
    if (std::abs(r.left - targetX) > 2 || std::abs(r.top - targetY) > 2) {
        SetWindowPos(hwnd, nullptr, targetX, targetY, w, hgt,
                     SWP_NOACTIVATE | SWP_NOZORDER);
    }
}

void CALLBACK ForegroundEventHookProc(HWINEVENTHOOK, DWORD, HWND hwnd,
                                      LONG idObject, LONG, DWORD, DWORD) {
    if (idObject == OBJID_WINDOW && hwnd && !g_unloading.load()) {
        RepositionSearchHostIfNeeded(hwnd);
    }
}

void WINAPI InstallSearchHookOnUiThread(PVOID) {
    if (g_unloading.load()) {
        return;
    }
    if (!g_fgEventHook) {
        g_fgEventHook = SetWinEventHook(
            EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
            ForegroundEventHookProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    }
    HWND fg = GetForegroundWindow();
    if (fg) {
        RepositionSearchHostIfNeeded(fg);
    }
    HWND cw = nullptr;
    while ((cw = FindWindowExW(nullptr, cw, L"Windows.UI.Core.CoreWindow", nullptr)) != nullptr) {
        RepositionSearchHostIfNeeded(cw);
    }
}

void WINAPI UninstallSearchHookOnUiThread(PVOID) {
    if (g_searchLocHook) {
        UnhookWinEvent(g_searchLocHook);
        g_searchLocHook = nullptr;
        g_searchHookPid = 0;
    }
    if (g_fgEventHook) {
        UnhookWinEvent(g_fgEventHook);
        g_fgEventHook = nullptr;
    }
}

void Wh_ModAfterInit() {
    if (g_processRole == ProcessRole::StartMenu || g_processRole == ProcessRole::SearchHost) {
        start_motion::AfterInit();
        return;
    }
    HWND taskbarWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (taskbarWnd) {
        RunOnTaskbarThread(taskbarWnd, AttachProc, taskbarWnd);
        RunOnTaskbarThread(taskbarWnd, InstallSearchHookOnUiThread, nullptr);
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_processRole == ProcessRole::StartMenu || g_processRole == ProcessRole::SearchHost) {
        start_motion::OnSettingsChanged();
        return;
    }
    if (g_weatherEvent) {
        SetEvent(g_weatherEvent);
    }
    if (g_cursorEvent) {
        SetEvent(g_cursorEvent);
    }
    QueueUiRefresh();
}

void Wh_ModUninit() {
    if (g_processRole == ProcessRole::StartMenu || g_processRole == ProcessRole::SearchHost) {
        start_motion::Uninit();
        return;
    }
    g_unloading.store(true);

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_cursorThread) {
        WaitForSingleObject(g_cursorThread, 5000);
        CloseHandle(g_cursorThread);
        g_cursorThread = nullptr;
    }
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 10000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    if (g_cursorsHidden.load() || Wh_GetIntValue(L"cursorsModified", 0)) {
        RestoreSystemCursors();
    }

    HWND taskbarWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (taskbarWnd) {
        RunOnTaskbarThread(taskbarWnd, UninstallSearchHookOnUiThread, nullptr);
        RunOnTaskbarThread(taskbarWnd, DetachProc, nullptr);
    }

    if (g_stopEvent) { CloseHandle(g_stopEvent); g_stopEvent = nullptr; }
    if (g_mediaEvent) { CloseHandle(g_mediaEvent); g_mediaEvent = nullptr; }
    if (g_weatherEvent) { CloseHandle(g_weatherEvent); g_weatherEvent = nullptr; }
    if (g_commandEvent) { CloseHandle(g_commandEvent); g_commandEvent = nullptr; }
    if (g_levelEvent) { CloseHandle(g_levelEvent); g_levelEvent = nullptr; }
    if (g_cursorEvent) { CloseHandle(g_cursorEvent); g_cursorEvent = nullptr; }

    Wh_Log(L"oled-shell unloaded cleanly");
}
