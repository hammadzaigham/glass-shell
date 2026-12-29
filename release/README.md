# Glass Shell Suite (v1.0.0)

A lightweight, native Windows 11 shell customization bundle built on [Windhawk](https://windhawk.net/).
No floating replacement docks or fake Start menus — everything modifies Windows' own UI natively with **0% idle CPU**.

## Highlights

- **Unified `glass-shell.wh.cpp` (`v1.0.0`)** targeting `explorer.exe`, `StartMenuExperienceHost.exe`, and `SearchHost.exe`:
  - **Taskbar Weather:** Minimal single-stroke rounded weather icons (`#E6E8ED`, `1.4px` weight, pure crescent moon on clear nights, Cloud Moon for partly cloudy nights), crisp 2-row popup header (`5°C` / `Clear` + `36px` icon / `H: L:`), compact 3-column metrics row (`Feels like` | `Humidity` | `Wind`), and smart dual-mode bottom strip (hourly icons & temps when dry, blue rain probability bars when rain is forecast).
  - **Taskbar Media:** Event-driven SMTC integration with headerless popup (session switcher pills right at the top when 2+ players exist), solid filled Play/Pause/Previous/Next icons inside a neutral frosted glass circle, matching rounded-square placeholder art for private browser sessions, clean underscore-to-space filename wrapping, fixed-height SPSC live output visualizer (freezes dimmed on pause without shifting extra bars), seeking (including paused sync), Shuffle/Repeat (disabled states stay muted gray), and stays visible when stopped (`hideMediaWhenIdle: false`).
  - **Micro-Interactions:** GPU-composited fade + scale icon morphs (Play ↔ Pause, weather icons), gentle track/session settle transitions, tactile hover/press scaling across controls, and anchor-locked popups with zero post-show drift.
  - **Start Menu & Search Motion:** Apple Spotlight fade + spring scale (or Raycast instant) with Windows' native vertical slide neutralized (`StartMenu.dll` `AnimationProvider`), continuous Start → Search handoff (no double fade-in), stationary `SearchUx.UI.dll` dismiss fade, `SetWindowRgn` hit-test clamping so clicks outside the visible Search card pass through and dismiss cleanly, and compact empty-search mode without deleting Windows search history.
  - **OLED Care:** Fail-safe idle cursor auto-hide (`GetCursorPos` wake, zero hook overhead while visible) and keeping an auto-hidden taskbar hidden when Start/Search opens.
- **Liquid Glass Stylers:** Borderless frosted styling for Taskbar, Start Menu, Search (including neutral translucent `#8C707070` text selection, zero blue selection tokens, crisp preview pane bottom margin), and Notification Center.
- **`preset.json` & `configs/*.json`:** Complete exported settings with selectable profiles (`full`, `widgets`, `start`, `taskbar`).
- **`install.ps1` / `restore.ps1`:** One-command installer with automatic backup & rollback.

## Prerequisites

Install [Windhawk](https://windhawk.net/), then install the stock Windhawk mods for your chosen profile:

- **Full profile:**
  - `windows-11-taskbar-styler`
  - `windows-11-start-menu-styler`
  - `windows-11-notification-center-styler`
  - `taskbar-auto-hide-speed`
  - `taskbar-autohide-better`
  - `taskbar-autohide-instant-show`
  - `instant-taskbar-thumbnail-previews`
  - `taskbar-button-click`
  - `invisible-borders`
  - `disable-web-search-in-start-menu`
  - `disable-feedback-hub-hotkey`
  - `snap-flyout-instant`
  - `cursor-auto-hide` *(optional if you use `glass-shell`'s built-in cursor auto-hide)*

## Quick Install

1. Open an **Administrator PowerShell** prompt in `release/`.
2. Run:
   ```powershell
   .\install.ps1 -Profile full
   ```
   Available profiles: `full` (default), `widgets`, `start`, `taskbar`.
3. Optional flag to turn off Windows' own Start menu recent items/recommendations:
   ```powershell
   .\install.ps1 -Profile full -HideWindowsRecent
   ```
4. If `glass-shell` is not yet compiled on your machine, open Windhawk, create/open **Glass Shell**, paste `mods/glass-shell.wh.cpp`, and click **Save & Compile**.
   *(Legacy `oled-shell` and `start-glass-motion` mods are automatically disabled to prevent double-hooking.)*

## Restore / Roll Back

Every run of `install.ps1` saves a timestamped backup under `backups\<timestamp>\`. To revert:

```powershell
.\restore.ps1
```

## Notes for Other Resolutions & Privacy

- **Start Menu positioning:** `windows-11-start-menu-styler.json` was tuned on a `2560×1600` display (`IdleBarTopMargin=400`, `SearchTopMargin=60`, `PaletteWidth=760`). Adjust those style constants in Windhawk if your vertical resolution differs (`1080p` / `1440p`).
- **Privacy:** With `autoLocation` enabled and blank coordinates, `glass-shell` queries `get.geojs.io` **once** to cache approximate city/coordinates locally, then fetches weather from `api.open-meteo.com`. Set `latitude` / `longitude` / `locationLabel` manually (with `autoLocation: false`) to skip IP lookup entirely.
