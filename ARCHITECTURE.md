# Architecture Decision: Windows 11 OLED Taskbar & Frosted Start Menu

**Target OS:** Windows 11 26H2 (`Build 26300.10253`, `ge_release.240331-1435`)  
**Current Environment:** Auto-hide already enabled (`StuckRects3` byte 8 = `0x03`). Windhawk is **not yet installed**; no local MSVC/Clang compiler (`Windows SDK 10.0.26100.0` / `28000.0` and `cargo.exe` are present).

---

## 1. Key Findings from Windhawk Ecosystem Audit (1,000 mods)

Inspected source code directly from `ramensoftware/windhawk-mods`:

| Mod | Mechanism & Key Discovery | Relevance |
| :--- | :--- | :--- |
| **`taskbar-auto-hide-speed`** (v1.2, m417z) | Hooks **both** paths: `SharedAnimations::TaskbarCollapseAnimation` / `TaskbarExpandAnimation` in `Taskbar.View.dll` (Win11 Composition `KeyFrameAnimation::Duration`, min 1 ms) **and** `TrayUI::SlideWindow` in `taskbar.dll` + `GetTickCount`/`Sleep` synced to `DwmFlush()`. | Modern Win11 uses the Composition path; `DwmFlush()` only affects the legacy `SlideWindow` path. |
| **`taskbar-autohide-instant-show`** (v2.2, Bo0ii) | Hooks `SetTimer` for `Shell_TrayWnd` / `Shell_SecondaryTrayWnd`: ID `3` = unhide delay (default ~50 ms), ID `2` = hide delay (default ~500 ms). Optional `edgeDetection` thread polls cursor (skip it to keep 0% idle CPU). | Directly gives instant hover reveal without polling. |
| **`taskbar-autohide-better`** (v1.2, Cirn09) | Hooks `CTaskBand::v_WndProc` + `CTaskListWnd::PermitAutoHide` so background flashing apps don't lock the taskbar open. | Great OLED safeguard; optional. |
| **`taskbar-auto-hide-delay`** (v1.0, nikitor32) | Out-of-process tool mod (`windhawk.exe -tool-mod`) posting `WM_TIMER` ID `2` after idle seconds (fixes 24H2+ sticky taskbar). | Polls every 300 ms — unneeded if event-driven. |
| **`windows-11-taskbar-styler`** (m417z) | Attaches via `InitializeXamlDiagnosticsEx` + `IVisualTreeServiceCallback2` (`VisualTreeWatcher`) and creates `XamlBlurBrush` (`XamlCompositionBrushBase` + `CreateBackdropBrush()`). | Exact targets: `Rectangle#BackgroundFill` and **`Rectangle#BackgroundStroke`** (1 px border/peek line!). |
| **`windows-11-start-menu-styler`** (m417z) | Same XAML diagnostics engine inside `StartMenuExperienceHost.exe` (+ `SearchHost.exe`). Note: legacy classic Start layout was removed in `26100.8328`/`26100.8524`. | Exact targets: `Border#AcrylicBorder`, `Border#AcrylicOverlay`, `StartDocked.StartSizingFrame`, `StartMenu.SearchBoxToggleButton > Grid > Border#BorderElement`. |
| **`taskbar-media-widget`** (204 KB) | Injects **native WinRT XAML** into the taskbar via `GetTaskbarXamlRoot(HWND)` (`CTaskBand` → `ITaskListWndSite` → `TaskbarHost` → `XamlRoot`). | Best reference for true in-tree XAML media pill. |
| **`taskbar-music-lounge`** (v4.0.2, 35 KB) | **Caveat:** Despite claiming "event-driven" in README, source uses a floating `CreateWindowInBand` (`ZBID_IMMERSIVE_NOTIFICATION`) popup + `SetTimer(IDT_POLL_MEDIA, 1000)`. | Avoid copying its polling timer or overlay window. |
| **`taskbar-weather`** (v1.6.1, DavidHiFi) | Separate `windhawk.exe -tool-mod` process, Open-Meteo HTTPS via WinHTTP (no API key), D2D/DirectWrite + GDI+ layered window. | Good reference for WinHTTP + Open-Meteo parsing & caching. |
| **Other popular mods** | `taskbar-fluent-media-player` (2.25 MB, full player + lyrics/visualizer), `taskbar-clock-customization` (225 KB, clock + weather + media + metrics), `taskbar-icon-size` (height/icon scaling), `taskbar-background-helper` (DWM backdrop companion to Taskbar Styler), `taskbar-dock-animation-plus`, `taskbar-on-top`, `taskbar-volume-control`. | Worth considering if composing existing mods instead of maintaining custom code. |

**Standalone alternatives:**
- **TranslucentTB:** Event-driven DWM `SetWindowCompositionAttribute` (`Acrylic`). **0% idle CPU**, ~15–40 MB RAM. Styling only (no auto-hide timing, Start menu, media, or weather).
- **ExplorerPatcher:** Replaces the Win11 XAML taskbar with a legacy Win10 taskbar — **incompatible** with `UWPSpy` and Win11 XAML stylers.
- **UWPSpy:** Live XAML inspector via DLL injection; useful for verifying Build `26300` element names once Windhawk/dev tools are up.

---

## 2. Architecture Comparison

*Note: RAM/CPU values are architectural estimates from reference designs, not yet benchmarked locally (Windhawk is not installed).*

| Criterion | Option 1: Single Unified C++ Windhawk Mod | Option 2: Windhawk C++ Shim + Rust `cdylib` | Option 3: Standalone Custom Injector (C++ / Rust) | Option 4: Existing Popular Windhawk Mods + Config |
| :--- | :--- | :--- | :--- | :--- |
| **Idle RAM (Daemon + Delta)** | ~15–30 MB Windhawk service/UI (headless service smaller) + **~2–6 MB** delta in `explorer.exe` / `StartMenuExperienceHost.exe` | Same daemon + **~4–10 MB** (duplicate runtime/allocator + FFI boundary) | **0 MB daemon** (exit after inject) or ~5 MB watcher; **~2–5 MB** delta in shell processes | ~15–30 MB daemon + **~10–25 MB** across 4–6 separate mods/tool processes |
| **Idle CPU & Wakeups** | **~0%** (event-driven SMTC + WinRT XAML + 15–30 min WinHTTP timer) | **~0%** (same model) | **~0%** (if purely event-driven) | Low, but higher if any mod polls (e.g., `taskbar-music-lounge` 1 s timer, `taskbar-auto-hide-delay` 300 ms) |
| **Crash Recovery (`explorer.exe` restart)** | **Automatic** (Windhawk engine re-injects) | Automatic (Windhawk engine re-injects) | **Manual** (must build/maintain process watcher + StartMenu hook) | **Automatic** |
| **Win11 Update Maintainability** | **High** (built-in Microsoft PDB symbol resolution + Windhawk Safe Mode `Ctrl+Win+W`) | Medium (PDB hooks in C++ + ABI glue + Rust `windows-rs` rebuilds) | **Low** (must ship own PDB downloader, symbol cache, and Detours/MinHook injector) | **Highest** (community/m417z update symbols quickly for 26H2+) |
| **Build Complexity** | **Low** (1 `.wh.cpp`, compiles inside Windhawk) | High (two toolchains, C ABI boundary, WinRT interop friction) | High (custom injector + loader + signing/AV false positives) | **Zero code** (settings/themes only; minor gap for OLED 1 px peek line) |

---

## 3. Recommended Architecture

- **If building a custom solution:** **Option 1 — Single unified C++ Windhawk mod (`custom-oled-shell.wh.cpp`)**. It matches Windhawk's native toolchain (no MSVC install needed — Windhawk bundles Clang), delivers the lowest maintenance cost with automatic PDB resolution and crash recovery, avoids C++/Rust FFI overhead around WinRT XAML types, and cleanly supports both `explorer.exe` and `StartMenuExperienceHost.exe` from one file with zero external mod dependencies.
- **Pragmatic alternative worth choosing first:** **Option 4** — install Windhawk and combine battle-tested mods (`taskbar-auto-hide-speed` + `taskbar-autohide-instant-show` + `windows-11-taskbar-styler` + `windows-11-start-menu-styler` + optionally `taskbar-weather` / `taskbar-media-widget` or `taskbar-clock-customization`), since m417z already maintains the exact `Taskbar.View.dll` and `StartMenuExperienceHost.exe` symbols across 26H2 builds.

---

## 4. Design Spec (for Option 1: `custom-oled-shell.wh.cpp`)

### Exact Hooks
- **`Taskbar.View.dll` (optional/modern Win11 auto-hide animation):**
  - `winrt::Taskbar::implementation::SharedAnimations::TaskbarCollapseAnimation(void)const`
  - `winrt::Taskbar::implementation::SharedAnimations::TaskbarExpandAnimation(void)const`
  - → Adjust `KeyFrameAnimation::Duration` (save original for `Wh_ModUninit`).
- **`taskbar.dll` (legacy auto-hide fallback):**
  - `TrayUI::SlideWindow(HWND, const RECT*, HMONITOR, bool, bool)` + thread-scoped `GetTickCount` / `Sleep` (synced to `DwmFlush()`).
- **`kernelbase.dll` / `user32.dll` (hover dwell delay):**
  - `SetTimer`: clamp `uElapse` for `Shell_TrayWnd` / `Shell_SecondaryTrayWnd` when `nIDEvent == 3` (unhide delay → `1` ms) and optionally `nIDEvent == 2` (hide delay).
- **`Windows.UI.Xaml.dll` (both `explorer.exe` and `StartMenuExperienceHost.exe`):**
  - `InitializeXamlDiagnosticsEx` + `IVisualTreeServiceCallback2` (`VisualTreeWatcher`) for safe, offset-free XAML access and clean restoration in `Wh_ModUninit`.

### Exact XAML Targets
- **Taskbar (`explorer.exe`):**
  - `Taskbar.TaskbarFrame > Grid#RootGrid > Taskbar.TaskbarBackground > Grid > Rectangle#BackgroundFill` → dark frosted `XamlCompositionBrushBase` (`CreateBackdropBrush()` + Gaussian blur + tint opacity) or `AcrylicBrush`.
  - `Rectangle#BackgroundStroke` → `Fill=Transparent` / `Visibility=Collapsed` (eliminates resting 1 px OLED peek line).
  - Left-side container inside `Taskbar.TaskbarFrame > Grid#RootGrid` → injected compact `StackPanel` (`HorizontalAlignment=Left`) holding Weather readout + auto-collapsing SMTC media pill (Prev / Play-Pause / Next + title).
- **Start Menu (`StartMenuExperienceHost.exe`):**
  - `Border#AcrylicBorder` / `Border#AcrylicOverlay` → Raycast-inspired dark frosted blur brush, crisp 1 px subtle border (`#28FFFFFF`), tighter corner radius.
  - `StartMenu.SearchBoxToggleButton > Grid > Border#BorderElement` (and `StartDocked.SearchBoxToggleButton#StartMenuSearchBox` fallback) → clean contrast matching Raycast styling.

### Threading Model (Zero UI-Thread Blocking)
1. **Explorer UI Thread (XAML DispatcherQueue / CoreDispatcher):** Hook callbacks, XAML visual tree edits, and widget clicks only. Zero file/network/sync-async `.get()` calls.
2. **Background Worker Thread (MTA WinRT apartment):**
   - Subscribes to `GlobalSystemMediaTransportControlsSessionManager` events (`CurrentSessionChanged`, `SessionsChanged`, `PlaybackInfoChanged`, `MediaPropertiesChanged`) — **0% idle polling**.
   - Runs Open-Meteo HTTPS fetch via WinHTTP on a `WaitForSingleObject(stopEvent, intervalMs)` timer (15–30 min; instant cancel on unload).
   - Marshals immutable snapshot structs back to the XAML UI thread via `Dispatcher.RunAsync` / `DispatcherQueue.TryEnqueue`.
3. **Clean Unload (`Wh_ModUninit`):** Signal `stopEvent`, join worker thread, revoke WinRT/SMTC event tokens, restore original `KeyFrameAnimation::Duration` and XAML brushes, remove injected `StackPanel`, and unadvise `VisualTreeWatcher`.
