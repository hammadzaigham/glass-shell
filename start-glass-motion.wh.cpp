// ==WindhawkMod==
// @id              start-glass-motion
// @name            Start Glass Motion
// @description     Fade the compact Windows 11 Start bar and show just the search field until typing.
// @version         1.2.0
// @author          Local
// @include         StartMenuExperienceHost.exe
// @include         SearchHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -lruntimeobject -lwindowsapp -luser32 -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- showRecent: false
  $name: Show recent items when search is empty
  $description: Leave off to show only the search bar until you type. This does not delete Windows search history.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <atomic>
#include <chrono>

using namespace winrt::Windows::UI::Xaml;
using Hosting::ElementCompositionPreview;

namespace {
// SearchHost owns the editable field and the results WebView. Keep the
// native layout measured so that entering a query doesn't move the field.
bool searchHost = false;
std::atomic<bool> showRecent{false}, unloading{false};
std::atomic<HWND> searchWindow{nullptr};
UINT refreshMessage, detachMessage;
constexpr UINT_PTR retryTimer = 0x53474D31;
int retries = 0;

struct SearchView {
    FrameworkElement root{nullptr}, field{nullptr}, results{nullptr};
    winrt::Windows::UI::Composition::CompositionClip original{nullptr};
    winrt::Windows::UI::Composition::CompositionClip appliedClip{nullptr};
    float clippedWidth = 0.0f;
    winrt::event_token changed{}, unloaded{};
    bool clipped = false;
    bool rich = false;
    bool hitTest = true;
};
[[clang::no_destroy]] SearchView search;
HWINEVENTHOOK searchShowHook = nullptr;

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
        if (!search.root || !search.field) return;
        winrt::hstring text;
        if (search.rich) {
            search.field.as<Controls::RichEditBox>().Document().GetText(
                winrt::Windows::UI::Text::TextGetOptions::None, text);
        } else {
            text = search.field.as<Controls::TextBox>().Text();
        }
        bool compact = !unloading && !showRecent &&
                       std::wstring_view(text).find_first_not_of(L" \t\r\n\u200B") == std::wstring_view::npos;
        float width = static_cast<float>(search.root.ActualWidth());
        auto visual = ElementCompositionPreview::GetElementVisual(search.root);
        if (compact == search.clipped) {
            if (!compact) return;
            // Re-apply if the panel resized or XAML replaced the clip on reopen.
            if (width > 0 && std::abs(search.clippedWidth - width) < 0.5f &&
                visual.Clip() == search.appliedClip) {
                return;
            }
        }
        if (compact) {
            if (width <= 0) return;
            auto compositor = visual.Compositor();
            auto rect = compositor.CreateRoundedRectangleGeometry();
            rect.Size({width, 56.0f});
            rect.CornerRadius({18.0f, 18.0f});
            if (!search.clipped) {
                search.original = visual.Clip();
                if (search.results) {
                    search.hitTest = search.results.IsHitTestVisible();
                    search.results.IsHitTestVisible(false);
                }
            }
            auto clip = compositor.CreateGeometricClip(rect);
            visual.Clip(clip);
            search.appliedClip = clip;
            search.clippedWidth = width;
        } else {
            visual.Clip(search.original);
            search.appliedClip = nullptr;
            search.clippedWidth = 0.0f;
            if (search.results) search.results.IsHitTestVisible(search.hitTest);
        }
        search.clipped = compact;
    } catch (...) {
        Wh_Log(L"Search layout unavailable: %08X", winrt::to_hresult());
    }
}

void DetachSearch() noexcept {
    try {
        if (search.field) {
            if (search.rich) search.field.as<Controls::RichEditBox>().TextChanged(search.changed);
            else search.field.as<Controls::TextBox>().TextChanged(search.changed);
            search.field.Unloaded(search.unloaded);
        }
        if (search.clipped) {
            ElementCompositionPreview::GetElementVisual(search.root).Clip(search.original);
            if (search.results) search.results.IsHitTestVisible(search.hitTest);
        }
    } catch (...) {}
    search = {};
}

void AttachSearch(HWND hwnd) noexcept {
    KillTimer(hwnd, retryTimer);
    if (unloading) return;
    if (search.field) {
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
            search.root = root;
            search.field = field;
            search.results = results;
            auto changed = [](auto const&, auto const&) { UpdateSearch(); };
            if (auto rich = field.try_as<Controls::RichEditBox>()) {
                search.rich = true;
                search.changed = rich.TextChanged(changed);
            } else {
                search.changed = field.as<Controls::TextBox>().TextChanged(changed);
            }
            search.unloaded = field.Unloaded([](auto const&, auto const&) { DetachSearch(); });
            UpdateSearch();
            return;
        }
    } catch (...) { DetachSearch(); }
    if (++retries < 60) SetTimer(hwnd, retryTimer, 100, nullptr);
}

LRESULT CALLBACK SearchProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg == detachMessage || msg == WM_NCDESTROY) {
        KillTimer(hwnd, retryTimer);
        DetachSearch();
        if (msg == detachMessage) return 0;
        searchWindow = nullptr;
    } else if (msg == refreshMessage || (msg == WM_TIMER && wp == retryTimer)) {
        if (msg == refreshMessage) retries = 0;
        AttachSearch(hwnd);
        return 0;
    } else if ((msg == WM_SHOWWINDOW && wp) || (msg == WM_ACTIVATE && LOWORD(wp) != WA_INACTIVE)) {
        PostMessage(hwnd, refreshMessage, 0, 0);
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

void WatchSearch(HWND hwnd) {
    if (!hwnd || searchWindow || unloading) return;
    WCHAR cls[80]{};
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId() || !GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) ||
        wcscmp(cls, L"Windows.UI.Core.CoreWindow")) return;
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, SearchProc, 0)) {
        searchWindow = hwnd;
        PostMessage(hwnd, refreshMessage, 0, 0);
    }
}

decltype(&CreateWindowExW) createWindow;
HWND WINAPI OnCreateWindow(DWORD ex, PCWSTR cls, PCWSTR name, DWORD style, int x, int y,
                           int w, int h, HWND parent, HMENU menu, HINSTANCE instance, LPVOID arg) {
    auto hwnd = createWindow(ex, cls, name, style, x, y, w, h, parent, menu, instance, arg);
    if (!(style & WS_CHILD)) WatchSearch(hwnd);
    return hwnd;
}

FrameworkElement Child(FrameworkElement const& parent, PCWSTR name) {
    if (parent) {
        int count = Media::VisualTreeHelper::GetChildrenCount(parent);
        for (int i = 0; i < count; ++i) {
            auto child = Media::VisualTreeHelper::GetChild(parent, i)
                             .try_as<FrameworkElement>();
            if (child && child.Name() == name) return child;
        }
    }
    return nullptr;
}

// Leave Windows in charge of the slide, focus, hit testing and dismissal.
// Fade the inner menu while the native animation runs on its parent.
void FadeMenu(bool opening) noexcept {
    try {
        auto window = Window::Current();
        if (!window || !window.Content()) return;
        auto root = window.Content().try_as<FrameworkElement>();
        auto frame = Child(root, L"FrameRoot");
        auto slide = Child(frame, L"AnimationRoot");
        auto menu = Child(slide, L"MainMenu");
        if (!menu || menu.Height() != 56) return;
        auto target = ElementCompositionPreview::GetElementVisual(menu);
        auto compositor = target.Compositor();
        auto fade = compositor.CreateScalarKeyFrameAnimation();
        auto linear = compositor.CreateLinearEasingFunction();
        if (opening) {
            // Wait for the first, fast part of the slide to pass.
            fade.Duration(std::chrono::milliseconds(170));
            fade.InsertKeyFrame(0, 0);
            fade.InsertKeyFrame(0.36f, 0);
            fade.InsertKeyFrame(1, 1, linear);
        } else {
            // Fade in 90 ms, then stay transparent until the shell has hidden
            // the window. Restore opacity even if the mod unloads mid-flight.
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
std::atomic<bool> installed{false};
Dismiss dismiss[2];
Entrance entrance[2];

template<int I>
void Close(void* self, int animation, int method, UINT64 stamp, const void* gesture, int edge) {
    FadeMenu(false);
    dismiss[I](self, animation, method, stamp, gesture, edge);
}

template<int I>
void Open(void* self, int method, UINT64 stamp, const void* gesture, int edge) {
    FadeMenu(true);
    entrance[I](self, method, stamp, gesture, edge);
}

bool InstallMotion(HMODULE startMenu) {
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{L"private: void __cdecl winrt::StartMenu::implementation::StartBlendedFlexFrame::PlayDismissAnimation(enum winrt::StartMenu::implementation::DockedAnimationTypes::AnimationType,enum winrt::StartMenu::implementation::DockedAnimationTypes::IMMERSIVELAUNCHERDISMISSMETHOD,unsigned __int64,struct winrt::WindowsUdk::UI::Input::GestureAnimationData const &,enum winrt::StartMenu::implementation::DockedAnimationTypes::TaskbarEdge)"},
         &dismiss[0], Close<0>, false},
        {{L"private: void __cdecl winrt::StartMenu::implementation::StartBlendedFlexFrame::PlayDismissAnimation_CP3_0625(enum winrt::StartMenu::implementation::DockedAnimationTypes::AnimationType,enum winrt::StartMenu::implementation::DockedAnimationTypes::IMMERSIVELAUNCHERDISMISSMETHOD,unsigned __int64,struct winrt::WindowsUdk::UI::Input::GestureAnimationData const &,enum winrt::StartMenu::implementation::DockedAnimationTypes::TaskbarEdge)"},
         &dismiss[1], Close<1>, true},
        {{L"private: void __cdecl winrt::StartMenu::implementation::StartBlendedFlexFrame::PlayEntranceAnimation_CP3_0625(enum winrt::StartMenu::implementation::DockedAnimationTypes::IMMERSIVELAUNCHERSHOWMETHOD,unsigned __int64,struct winrt::WindowsUdk::UI::Input::GestureAnimationData const &,enum winrt::StartMenu::implementation::DockedAnimationTypes::TaskbarEdge)"},
         &entrance[1], Open<1>, true},
        {{L"private: void __cdecl winrt::StartMenu::implementation::StartBlendedFlexFrame::PlayEntranceAnimation(enum winrt::StartMenu::implementation::DockedAnimationTypes::IMMERSIVELAUNCHERSHOWMETHOD,unsigned __int64,struct winrt::WindowsUdk::UI::Input::GestureAnimationData const &,enum winrt::StartMenu::implementation::DockedAnimationTypes::TaskbarEdge)"},
         &entrance[0], Open<0>, false},
    };
    return WindhawkUtils::HookSymbols(startMenu, hooks, ARRAYSIZE(hooks));
}

// On a cold launch the shell loads StartMenu.dll from a different system
// package. Wait for the host's own module, including the init/after-init race.
void InstallWhenReady(HMODULE module) {
    if (module && !installed.load() && module == GetModuleHandleW(L"StartMenu.dll") &&
        !installed.exchange(true)) {
        if (InstallMotion(module)) {
            Wh_ApplyHookOperations();
        } else {
            Wh_Log(L"Start animation symbols unavailable, keeping native motion");
        }
    }
}

decltype(&LoadLibraryExW) loadLibrary;
HMODULE WINAPI OnLibraryLoaded(PCWSTR path, HANDLE file, DWORD flags) {
    auto module = loadLibrary(path, file, flags);
    if (!installed.load()) InstallWhenReady(module);
    return module;
}
}  // namespace

BOOL Wh_ModInit() {
    WCHAR path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    searchHost = _wcsicmp(wcsrchr(path, L'\\') + 1, L"SearchHost.exe") == 0;
    if (searchHost) {
        showRecent = Wh_GetIntSetting(L"showRecent") != 0;
        refreshMessage = RegisterWindowMessageW(L"StartGlassMotion.Refresh");
        detachMessage = RegisterWindowMessageW(L"StartGlassMotion.Detach");
        return WindhawkUtils::SetFunctionHook(CreateWindowExW, OnCreateWindow, &createWindow);
    }
    if (auto module = GetModuleHandleW(L"StartMenu.dll")) {
        installed = true;
        return InstallMotion(module);
    }
    auto base = GetModuleHandleW(L"kernelbase.dll");
    if (!base) return FALSE;
    auto loader = reinterpret_cast<decltype(&LoadLibraryExW)>(
        GetProcAddress(base, "LoadLibraryExW"));
    return loader && WindhawkUtils::SetFunctionHook(loader, OnLibraryLoaded, &loadLibrary);
}

void CALLBACK OnSearchShow(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject, LONG idChild,
                           DWORD, DWORD) {
    if (idObject == OBJID_WINDOW && idChild == CHILDID_SELF && hwnd) {
        WatchSearch(hwnd);
        if (hwnd == searchWindow.load()) PostMessage(hwnd, refreshMessage, 0, 0);
    }
}

void Wh_ModAfterInit() {
    if (searchHost) {
        searchShowHook = SetWinEventHook(
            EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr, OnSearchShow,
            GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
        EnumWindows([](HWND hwnd, LPARAM) -> BOOL {
            WatchSearch(hwnd);
            return !searchWindow;
        }, 0);
        return;
    }
    InstallWhenReady(GetModuleHandleW(L"StartMenu.dll"));
}

void Wh_ModSettingsChanged() {
    showRecent = Wh_GetIntSetting(L"showRecent") != 0;
    if (auto hwnd = searchWindow.load()) PostMessage(hwnd, refreshMessage, 0, 0);
}

void Wh_ModUninit() {
    unloading = true;
    if (searchShowHook) {
        UnhookWinEvent(searchShowHook);
        searchShowHook = nullptr;
    }
    if (auto hwnd = searchWindow.load()) {
        SendMessage(hwnd, detachMessage, 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, SearchProc);
    }
}

