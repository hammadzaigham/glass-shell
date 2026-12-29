<div align="center">

# Glass Shell

**Native Liquid Glass taskbar widgets, Start Menu, and Search for Windows 11.**

Built on [Windhawk](https://windhawk.net/). No floating overlay docks, no replacement shells, and **0% idle CPU**.

![Windows 11](https://img.shields.io/badge/Windows-11-0078D4?style=flat-square&logo=windows11&logoColor=white)
![Release](https://img.shields.io/badge/Release-v1.0.0-141418?style=flat-square)
![C++23](https://img.shields.io/badge/C%2B%2B23-WinRT%20%2F%20XAML-4A4A52?style=flat-square)
![Idle CPU](https://img.shields.io/badge/Idle%20CPU-0%25-2E8B57?style=flat-square)

<br>

<img src="assets/search-bar.png" alt="Glass Shell compact search bar over wallpaper" width="760">

</div>

---

## Showcase

<table>
  <tr>
    <td align="center" width="50%">
      <img src="assets/weather-popup.png" alt="Glass Shell weather popup over wallpaper" width="330">
      <br>
      <sub><b>Weather:</b> Minimal rounded icons, two-row header, compact metrics row, and a smart hourly/rain strip on frosted glass.</sub>
    </td>
    <td align="center" width="50%">
      <img src="assets/media-popup.png" alt="Glass Shell media popup with custom artwork and metadata" width="360">
      <br>
      <img src="assets/media-pill.png" alt="Glass Shell inline taskbar media pill" width="190">
      <br>
      <sub><b>Media:</b> Headerless SMTC controls with album art, multi-session switcher pills, solid transport icons, and a fixed-height visualizer.</sub>
    </td>
  </tr>
  <tr>
    <td colspan="2" align="center">
      <img src="assets/search-results.png" alt="Glass Shell search results panel with frosted liquid glass" width="740">
      <br>
      <sub><b>Search:</b> Borderless frosted glass with neutral selection, tight result spacing, aligned scrollbar and preview pane, and click-through dismissal.</sub>
    </td>
  </tr>
</table>

---

## Why Glass Shell

Most Windows 11 desktop tweaks rely on separate Electron or WPF overlays that fight Explorer focus, trigger unnecessary wakeups, and break when you press Alt+Tab. Glass Shell modifies Windows' own WinRT XAML visual trees inside a single Windhawk mod ([`glass-shell.wh.cpp`](glass-shell.wh.cpp)).

- **One unified mod:** Handles taskbar widgets, Start Menu motion, Search motion, and cursor auto-hide across `explorer.exe`, `StartMenuExperienceHost.exe`, and `SearchHost.exe` without separate conflicting scripts.
- **Event-driven, zero polling:** Subscribes directly to Windows media session events and refreshes weather every 15 to 120 minutes on a background thread.
- **Plays well with Taskbar Styler:** Injects directly into `Taskbar.TaskbarFrame > Grid#RootGrid` instead of competing for XAML diagnostics hooks.
- **Clean unload:** Removing or disabling the mod strips injected controls, restores stock animations, clears custom hit-test regions, and releases event handlers cleanly.

---

## Features

### Weather
- **Two-line taskbar pill:** Stacks the bold temperature (`12px`) over a muted location line (`10.5px`) beside an `18×18` icon, matching the media pill's rhythm with no bullet separator. Hiding location collapses the second line so the temperature centers automatically.
- **Minimal single-stroke icons:** Custom `24×24` rounded icons (`#E6E8ED`, `1.4px` weight) without gradients, glow, or clutter. Uses a pure crescent moon for clear nights (`WMO 0`), a cloud moon for partly cloudy nights (`WMO 1–2`), and matching sun, cloud, fog, drizzle, sleet, rain, showers, snow, and storm glyphs.
- **Clean popup layout:** Two-row header (`5°C` / `Clear` aligned with a `36px` icon and `H: L:`) over a single three-column metrics row (`Feels like` | `Humidity` | `Wind`).
- **Dual-mode forecast strip:** Displays hourly temperatures and icons (`Dry through 3AM`) when dry, then switches to blue rain probability bars whenever precipitation appears in the forecast.
- **Flexible settings:** Metric or imperial units, auto-detected or manual coordinates, 4 to 8 forecast hours, `12h`/`24h`/locale time formats, and individual metric toggles.

### Media (SMTC)
- **Headerless popup:** Removes redundant `Now playing` titles and status badges. Shows session switcher pills directly at the top when two or more players are active, or places the muted app name under the title when artist metadata is missing.
- **Solid transport icons:** Optically centered filled Play, Pause, Previous, and Next icons inside a neutral frosted glass circle. Disabled Shuffle and Repeat buttons stay muted gray.
- **Matching private-session artwork:** Replaces bright white browser incognito placeholders with a dark rounded-square globe icon that matches the rest of the card.
- **Steady audio visualizer:** Fixed-height bar or waveform meter that never jumps or adds extra bars on pause, redraw, or session switch. Holds the last played waveform dimmed while paused.
- **Everyday details:** Seek bar synced while paused, underscore-to-space cleanup for untagged filenames, scroll-wheel skip or volume control, and stopped sessions kept visible by default (`hideMediaWhenIdle: false`).

### Start Menu & Search
- **No vertical slide:** Cancels Windows 11's native upward/downward slide inside `StartMenu.dll` and `SearchUx.UI.dll` at the source.
- **Choice of motion:** Pick **Apple Spotlight** (`fade`: `160ms` ease-out with spring scale) or **Raycast** (`instant`: zero latency) live in Windhawk Settings.
- **Seamless Start to Search handoff:** Opens `SearchHost` already opaque with no double fade-in flash, then fades out cleanly in place (`90ms`) on close.
- **Accurate click-outside dismissal:** Clamps `SearchHost`'s Win32 hit-test region (`SetWindowRgn`) to the visible rounded card so clicks in transparent margins pass through and dismiss immediately.
- **Refined results styling:** Neutral `#8C707070` text selection, zero harsh blue highlights, tight spacing below the search input, aligned scrollbar and preview pane, and optional compact empty search (without clearing Windows history).

### Micro-Interactions & OLED Care
- **Smooth compositor motion:** Fade-and-scale morphs on Play/Pause and weather icons, gentle content settle on track or session switches, tactile hover/press feedback, and anchor-locked popups that never drift after opening.
- **Fail-safe cursor auto-hide:** Hides idle mouse cursors automatically with zero hook overhead while visible.
- **Auto-hide taskbar protection:** Keeps an auto-hidden taskbar out of sight during Start and Search focus transitions while letting bottom-edge pointer movement reveal it right away.

---

## Quick Start

### 1. Prerequisites
Install [Windhawk](https://windhawk.net/), then install the stock mods included in your chosen profile:

| Profile | Included Mods |
| :--- | :--- |
| **`full`** *(default)* | `glass-shell`, Taskbar/Start Menu/Notification Center Stylers, auto-hide tuning, instant thumbnail previews, `invisible-borders`, `disable-web-search-in-start-menu`, `disable-feedback-hub-hotkey`, `snap-flyout-instant` |
| **`widgets`** | `glass-shell` + `windows-11-taskbar-styler` |
| **`start`** | `glass-shell` + `windows-11-start-menu-styler` + `disable-web-search-in-start-menu` |
| **`taskbar`** | `windows-11-taskbar-styler`, auto-hide tuning, and thumbnail preview mods |

### 2. Install
Download `glass-shell-v1.0.0.zip` from the [latest release](https://github.com/hammadzaigham/glass-shell/releases/latest), extract it, open an **Administrator PowerShell** prompt in the extracted folder, and run:

```powershell
.\install.ps1 -Profile full
```

Add `-HideWindowsRecent` if you also want to turn off Windows' built-in Start Menu recent items and recommendations:

```powershell
.\install.ps1 -Profile full -HideWindowsRecent
```

Then open Windhawk, create or open **Glass Shell**, paste [`glass-shell.wh.cpp`](glass-shell.wh.cpp) (also included at `mods/glass-shell.wh.cpp`), and click **Save & Compile**.

*Legacy `oled-shell` and `start-glass-motion` mods are disabled automatically by `install.ps1` to avoid double-hooking.*

### 3. Roll Back
Every run of `install.ps1` saves a timestamped backup in `backups/<timestamp>/`. Revert your previous setup anytime with:

```powershell
.\restore.ps1
```

---

## Configuration & Privacy

- **Live settings:** Adjust layout, units, forecast hours, meter style, motion preset, widget order, corner radii, and cursor auto-hide inside **Glass Shell -> Settings**. Changes apply live with no Explorer restart required.
- **Display scaling:** `configs/windows-11-start-menu-styler.json` was tuned on a `2560×1600` screen (`IdleBarTopMargin=400`, `SearchTopMargin=60`, `PaletteWidth=760`). Adjust those style constants in Windhawk if your display is `1080p` or `1440p`.
- **Privacy:** When `autoLocation` is enabled and coordinates are empty, `glass-shell` queries `get.geojs.io` **once** to cache your approximate location locally, then polls weather from `api.open-meteo.com`. Turn `autoLocation` off and fill in `latitude`, `longitude`, and `locationLabel` manually to skip IP geolocation entirely.

---

## Repository Layout

| Path | Description |
| :--- | :--- |
| [`glass-shell.wh.cpp`](glass-shell.wh.cpp) | Unified v1.0.0 Windhawk mod (`explorer.exe`, `StartMenuExperienceHost.exe`, `SearchHost.exe`) |
| [`configs/`](configs/) | Exported JSON settings for `glass-shell` and companion Windhawk mods |
| [`release/`](release/) | Ready-to-install bundle (`install.ps1`, `restore.ps1`, `preset.json`, `configs/`, `mods/`) |
| [`assets/`](assets/) | Showcase screenshots used in this README |
| [`ARCHITECTURE.md`](ARCHITECTURE.md) | Research notes, benchmarks, and architectural decisions |

<sub><i>`oled-shell.wh.cpp` and `start-glass-motion.wh.cpp` remain as historical pre-merge sources; `glass-shell.wh.cpp` replaces both.</i></sub>
