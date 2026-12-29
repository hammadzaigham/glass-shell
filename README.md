<div align="center">

# Glass Shell

**Native Liquid Glass taskbar widgets, Start Menu, and Search for Windows 11.**

Built on [Windhawk](https://windhawk.net/) with zero floating overlay docks, zero replacement shells, and **0% idle CPU**.

![Windows 11](https://img.shields.io/badge/Windows-11-0078D4?style=flat-square&logo=windows11&logoColor=white)
![Windhawk](https://img.shields.io/badge/Windhawk-2.0.0-141418?style=flat-square)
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
      <sub><b>Weather Popup</b> — Minimal single-stroke icons, 2-row header, 3-column metrics, and dual-mode hourly / rain strip over live frosted glass.</sub>
    </td>
    <td align="center" width="50%">
      <img src="assets/media-popup.png" alt="Glass Shell media popup with custom artwork and metadata" width="360">
      <br>
      <img src="assets/media-pill.png" alt="Glass Shell inline taskbar media pill" width="190">
      <br>
      <sub><b>Media Popup &amp; Taskbar Pill</b> — Headerless SMTC controls with album artwork, title/artist/album metadata, multi-session switcher pills, solid filled transport icons, and fixed-height visualizer.</sub>
    </td>
  </tr>
  <tr>
    <td colspan="2" align="center">
      <img src="assets/search-results.png" alt="Glass Shell search results panel with frosted liquid glass" width="740">
      <br>
      <sub><b>Search &amp; Preview</b> — Borderless Liquid Glass panel with neutral selection tokens (zero harsh blue), crisp preview pane spacing, and click-through <code>SetWindowRgn</code> dismissal.</sub>
    </td>
  </tr>
</table>

---

## Why Glass Shell?

Most Windows 11 shell customizations run a separate Electron/WPF overlay that fights Explorer focus, adds idle CPU wakeups, and breaks on alt-tab. **Glass Shell modifies Windows' own WinRT XAML visual trees in place** inside a single unified Windhawk mod (`glass-shell.wh.cpp`) with clean `Wh_ModUninit()` restoration.

- **Single unified mod** — Replaces separate weather, media, cursor-hide, and Start/Search motion scripts with one conflict-free binary (`explorer.exe`, `StartMenuExperienceHost.exe`, `SearchHost.exe`).
- **Event-driven architecture** — Subscribes directly to Windows SMTC events and refreshes weather on a configurable low-frequency timer (`15–120 min`). No busy polling loops.
- **Zero Taskbar Styler conflict** — Injects directly into `Taskbar.TaskbarFrame > Grid#RootGrid` without fighting `InitializeXamlDiagnosticsEx`.
- **Clean unloading** — Removes injected elements, restores stock animations, clears `SetWindowRgn` hit-test regions, and revokes event tokens cleanly.

---

## Features

### Taskbar Weather
- **Cohesive minimal icon set** — Custom `24×24` single-stroke rounded `<Path>` icons (`#E6E8ED`, `1.4px` visual weight, no stars/gradients/glow). Uses a pure crescent moon for clear skies (`WMO 0`), Cloud Moon for partly cloudy nights (`WMO 1–2`), plus sun, cloud sun, cloud, fog, drizzle, sleet, rain, showers, snow, and storm variants.
- **Focused hierarchy** — Crisp 2-row header (`5°C` / `Clear` aligned against a `36px` icon and `H: L:`) over a single compact 3-column metrics row (`Feels like` | `Humidity` | `Wind`).
- **Dual-mode bottom strip** — Shows hourly temperatures and condition icons (`Dry through 3AM`) when dry instead of wasted `0%` bars; automatically switches to blue rain probability bars whenever precipitation is in the forecast.
- **Live customization** — Metric or imperial, manual coordinates or one-time auto-detect, custom hour count (`4–8`), `12h` / `24h` / locale time formatting, and per-tile visibility toggles.

### Taskbar Media (SMTC)
- **Headerless layout** — Drops redundant `Now playing` titles and status badges. Shows session switcher pills directly at the top when 2+ players are active, or displays the muted app name under the title when single-session artist metadata is missing.
- **Solid transport icons** — Optically centered solid filled Play, Pause, Previous, and Next `<Path>` geometry inside a neutral frosted glass circle (`Button#GlassPlayback`), with disabled Shuffle/Repeat states kept muted gray.
- **Privacy-friendly placeholders** — Replaces harsh white incognito thumbnails (`A site is playing media`) with a matching dark rounded-square globe icon.
- **SPSC live audio visualizer** — Fixed-height GPU-composited bar or waveform meter gated by a single-producer/single-consumer sequence counter so pause, redraws, and session switches never shift extra bars. Holds the last played waveform frozen & dimmed when paused.
- **Thoughtful details** — Paused-sync seek bar, clean underscore-to-space wrapping for untagged local filenames, scroll-wheel track skip or volume, optional `hideMediaWhenIdle` (defaults to keeping stopped sessions visible), and instant click-to-switch popups.

### Start Menu & Search Motion
- **No vertical slide** — Neutralizes Windows 11's `StartMenu.dll` `AnimationProvider` root/per-element translation animations and `SearchUx.UI.dll`'s `IUIElement9::Translation` animations cleanly at the source.
- **Apple Spotlight or Raycast motion** — Choose between `fade` (smooth `160ms` ease-out + critically damped spring scale) or `instant` (zero latency) directly in Windhawk Settings.
- **Continuous Start → Search handoff** — Opens `SearchHost` immediately opaque with no double fade-in blink, and fades out cleanly in place on dismiss (`90ms`).
- **Exact hit-test dismissal** — Clamps `SearchHost`'s Win32 `CoreWindow` region via `SetWindowRgn` to the visible rounded card so clicks in transparent margins pass through and dismiss immediately.
- **Compact empty search** — Optionally hides recent items on empty search without deleting Windows search history.

### Micro-Interactions & OLED Care
- **GPU-composited feel** — Smooth Play ↔ Pause and weather icon morphs, gentle opacity + upward settle on track/session switches, tactile hover/press scaling across every control and chip, and anchor-locked popups with zero post-show drift.
- **Fail-safe cursor auto-hide** — Hides system cursors after an idle timeout using a lightweight background check with zero hook overhead while visible.
- **Auto-hide taskbar protection** — Keeps an auto-hidden taskbar hidden during Start/Search focus handoffs (moving the pointer to the bottom edge still reveals it immediately).

---

## Quick Start

### 1. Prerequisites
Install [Windhawk](https://windhawk.net/), then install the stock Windhawk mods used by your chosen profile:

| Profile | Included Mods |
| :--- | :--- |
| **`full`** *(default)* | `glass-shell` + Taskbar, Start Menu, & Notification Center Stylers + auto-hide, instant thumbnail previews, `invisible-borders`, `disable-web-search-in-start-menu`, `disable-feedback-hub-hotkey`, `snap-flyout-instant` |
| **`widgets`** | `glass-shell` + `windows-11-taskbar-styler` |
| **`start`** | `glass-shell` + `windows-11-start-menu-styler` + `disable-web-search-in-start-menu` |
| **`taskbar`** | `windows-11-taskbar-styler`, auto-hide tuning, and thumbnail preview mods |

### 2. Install
Open an **Administrator PowerShell** prompt inside `release/` and run:

```powershell
.\install.ps1 -Profile full
```

Optional flag to also disable Windows' native Start Menu recent items and recommendations:

```powershell
.\install.ps1 -Profile full -HideWindowsRecent
```

Then open Windhawk, create or open **Glass Shell**, paste [`glass-shell.wh.cpp`](glass-shell.wh.cpp), and click **Save & Compile**.
*(Any legacy `oled-shell` or `start-glass-motion` mods are automatically disabled by `install.ps1` to prevent double-hooking.)*

### 3. Roll Back
Every run of `install.ps1` creates a timestamped backup under `release/backups/<timestamp>/`. To restore your previous settings:

```powershell
.\restore.ps1
```

---

## Configuration & Notes

- **Live settings:** Everything in **Glass Shell → Settings** (layout, units, forecast hours, meter style, motion mode, widget order, corner radii, cursor auto-hide) applies live without restarting Explorer.
- **Display scaling & resolution:** `configs/windows-11-start-menu-styler.json` is tuned on a `2560×1600` display (`IdleBarTopMargin=400`, `SearchTopMargin=60`, `PaletteWidth=760`). Adjust those style constants in Windhawk if you use `1080p` or `1440p`.
- **Privacy:** With `autoLocation` enabled and blank coordinates, `glass-shell` queries `get.geojs.io` **once** to cache approximate location locally, then fetches weather from `api.open-meteo.com`. Set `latitude`, `longitude`, and `locationLabel` manually (with `autoLocation: false`) to disable IP geolocation completely.

---

## Repository Layout

| Path | Description |
| :--- | :--- |
| [`glass-shell.wh.cpp`](glass-shell.wh.cpp) | Unified v2.0.0 Windhawk mod (`explorer.exe`, `StartMenuExperienceHost.exe`, `SearchHost.exe`) |
| [`configs/`](configs/) | Exported JSON settings for `glass-shell` and companion Windhawk mods |
| [`release/`](release/) | Ready-to-install bundle (`install.ps1`, `restore.ps1`, `preset.json`, `configs/`, `mods/`) |
| [`assets/`](assets/) | Live showcase screenshots used in this README |
| [`ARCHITECTURE.md`](ARCHITECTURE.md) | Research, benchmarks, and architectural decisions |

<sub><i>`oled-shell.wh.cpp` and `start-glass-motion.wh.cpp` are retained as legacy pre-merge sources; `glass-shell.wh.cpp` supersedes both.</i></sub>
