# Glass Shell v1.0.0

Native Liquid Glass taskbar widgets, Start Menu, and Search customization for Windows 11, built on [Windhawk](https://windhawk.net/) with **0% idle CPU**. Everything modifies Windows' own UI directly without floating overlay docks or replacement shells.

## What's Inside

- **`mods/glass-shell.wh.cpp` (`v1.0.0`):** Single unified Windhawk mod targeting `explorer.exe`, `StartMenuExperienceHost.exe`, and `SearchHost.exe`.
- **`configs/*.json` & `preset.json`:** Exported Liquid Glass settings for Taskbar, Start Menu, Search, Notification Center, and companion mods.
- **`install.ps1` / `restore.ps1`:** Profile-based installer (`full`, `widgets`, `start`, `taskbar`) with automatic backup and rollback.

## Highlights

- **Weather:** Two-line taskbar pill (bold temperature over muted location, no bullet separator) with an `18×18` icon matching the media pill. Popup pairs minimal single-stroke rounded icons (pure crescent moon on clear nights) with a two-row header, compact three-column metrics row, and a dual-mode hourly/rain strip.
- **Media (SMTC):** Headerless popup with session switcher pills, solid filled Play/Pause/Previous/Next icons inside a neutral frosted circle, dark rounded-square placeholder art for private browser sessions, clean filename wrapping, fixed-height visualizer that holds dimmed on pause, and stopped sessions kept visible by default.
- **Start Menu & Search:** Native vertical slides neutralized in `StartMenu.dll` and `SearchUx.UI.dll`, selectable Apple Spotlight (`fade`) or Raycast (`instant`) motion, seamless Start-to-Search handoff, `SetWindowRgn` click-through dismissal, aligned scrollbar and preview pane, and neutral `#8C707070` text selection.
- **Micro-Interactions & OLED Care:** Smooth icon morphs, track settle transitions, tactile hover/press feedback, anchor-locked popups, idle cursor auto-hide, and auto-hidden taskbar protection during Start/Search focus changes.

## Prerequisites

Install [Windhawk](https://windhawk.net/) and the stock mods for your chosen profile:

- **`full`** *(default)*:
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
- **`widgets`**: `windows-11-taskbar-styler`
- **`start`**: `windows-11-start-menu-styler`, `disable-web-search-in-start-menu`
- **`taskbar`**: `windows-11-taskbar-styler`, auto-hide tuning, and instant thumbnail preview mods

## Install

1. Open an **Administrator PowerShell** prompt in this extracted folder.
2. Run:

   ```powershell
   .\install.ps1 -Profile full
   ```

   Optional flag to also disable Windows' native Start Menu recent items and recommendations:

   ```powershell
   .\install.ps1 -Profile full -HideWindowsRecent
   ```

3. Open Windhawk, create or open **Glass Shell**, paste `mods/glass-shell.wh.cpp`, and click **Save & Compile**.

*Legacy `oled-shell` and `start-glass-motion` mods are disabled automatically to prevent double-hooking.*

## Roll Back

Every run of `install.ps1` creates a timestamped backup under `backups\<timestamp>\`. Restore your previous settings anytime with:

```powershell
.\restore.ps1
```

## Resolution & Privacy Notes

- **Other resolutions:** `configs/windows-11-start-menu-styler.json` was tuned on a `2560×1600` display (`IdleBarTopMargin=400`, `SearchTopMargin=60`, `PaletteWidth=760`). Adjust those constants in Windhawk for `1080p` or `1440p`.
- **Privacy:** With `autoLocation` enabled and blank coordinates, `glass-shell` queries `get.geojs.io` **once** to cache approximate coordinates locally, then fetches weather from `api.open-meteo.com`. Disable `autoLocation` and set `latitude`, `longitude`, and `locationLabel` manually to skip IP geolocation entirely.
