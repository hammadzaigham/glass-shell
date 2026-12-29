# Glass Shell (Windows 11)

Lightweight, native Windows 11 OLED taskbar, Start menu, and Search customization built on [Windhawk](https://windhawk.net/) with **0% idle CPU**.

## Repository Structure

- [`glass-shell.wh.cpp`](glass-shell.wh.cpp) — Unified v2.0.0 Windhawk mod targeting `explorer.exe`, `StartMenuExperienceHost.exe`, and `SearchHost.exe`.
- [`configs/`](configs/) — Exported Windhawk mod settings (`glass-shell`, Taskbar Styler, Start Menu Styler, Notification Center Styler, auto-hide & thumbnail tweaks).
- [`release/`](release/) — Ready-to-install bundle with [`install.ps1`](release/install.ps1), [`restore.ps1`](release/restore.ps1), [`preset.json`](release/preset.json), and [`release/README.md`](release/README.md).
- [`ARCHITECTURE.md`](ARCHITECTURE.md) — Design and architecture notes.

*(Note: `oled-shell.wh.cpp` and `start-glass-motion.wh.cpp` are kept only as legacy pre-merge sources; `glass-shell.wh.cpp` replaces both.)*

## Quick Start

1. Install [Windhawk](https://windhawk.net/) and the prerequisite stock mods listed in [`release/README.md`](release/README.md).
2. Open **Administrator PowerShell** in `release/` and run:
   ```powershell
   .\install.ps1 -Profile full
   ```
3. Compile `glass-shell.wh.cpp` inside Windhawk (**Save & Compile**).

## Key Features

- **Weather:** Minimal single-stroke rounded icons (pure crescent moon for clear night, Cloud Moon for partly cloudy night), 2-row hero header (`5°C` / `Clear` + `36px` icon / `H: L:`), compact 3-column metrics (`Feels like` | `Humidity` | `Wind`), and dual-mode bottom strip (hourly temps + icons when dry, blue rain probability bars when rain is forecast).
- **Media:** Headerless SMTC popup (session switcher pills on top for 2+ players), solid filled Play/Pause/Previous/Next icons inside a neutral frosted glass circle, matching dark rounded-square placeholder art for private browser sessions, clean filename wrapping, frozen SPSC live output visualizer, paused-sync seek bar, and Shuffle/Repeat (disabled states stay muted gray).
- **Start Menu & Search:** Apple Spotlight fade + spring scale with native vertical slide neutralized (`StartMenu.dll`), continuous Start → Search handoff, stationary `SearchUx.UI.dll` dismiss fade, `SetWindowRgn` click-through hit-test clamping, compact empty-search mode, and neutral `#8C707070` text selection with zero stray borders.
- **Micro-Interactions & OLED Care:** GPU-composited hover/press scaling, Play↔Pause & weather icon morphs, track settle transitions, anchor-locked popups, idle cursor auto-hide, and keeping an auto-hidden taskbar hidden on Start/Search.
