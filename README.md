# Sensin Prototype 2 Mod

Made by Sensin (akaSensin on GitHub) | itssensin on Nexus Mods  
Links: https://bio.site/Sensin.mod  
Nexus Mods: https://www.nexusmods.com/profile/Itssensin/mods  
GitHub: https://github.com/akaSensin

A native C++ proxy DLL (`winmm.dll`) gameplay, vehicle control, camera, time, and postcycle color editor mod for **Prototype 2** (no Lua scripts or external mod loaders required).

## Features

- **Player**
  - God Mode (`F6`)
  - Jump Height Multiplier (`1.0x` - `10.0x`)
  - Punch / Attack Power Multiplier (`1.0x` - `25.0x`)
- **World & Time**
  - No Police / Disable Army (`F8`)
  - No Vehicles (`F9`, includes civilian traffic, army vehicles, and tanks)
  - Time of Day slider (`0.00h` - `24.00h`)
  - Lock Time of Day toggle
  - Time Speed Multiplier (`1.0x` - `60.0x`) for faster day/night cycles
- **GTA-Style Vehicle Control**
  - Enter and drive any nearby car or tank (`F7`)
  - Player is hidden and silenced inside the vehicle and exits safely at the vehicle's current location
  - Adjustable Car Max Speed, Tank Max Speed, and Enter Radius
- **Camera & Photo Mode**
  - Photo Mode (`F11`): Free Camera + Game World Pause + Disable HUD
  - Standalone Game World Pause and Disable HUD toggles
  - Custom FOV (`45` - `120` degrees)
  - Lossless PNG Screenshot capture (`F12`, saved to the `Screenshots` folder, includes Postcycle grading and excludes mod UI)
- **Postcycle / Color Editor**
  - Real-time D3D9 pixel shader grading (Red, Green, Blue, Brightness, Contrast, Saturation, Vignette) + Engine Exposure
  - Built-in presets (Default, Warm, Noir, Cold, Infected, Vivid)
  - **Share Codes**: Copy and Paste your Postcycle color settings (`P2PC1:...`) via the Windows clipboard
- **7 Built-in UI Languages**
  - English, Egyptian Arabic, Russian, Portuguese, Spanish, German, and Turkish

## Important Notes & Known Limitations

- **DRM Compatibility:** This mod may not work on DRM-protected versions of Prototype 2.
- **Time of Day / Night Mode:** Prototype 2 does not have a built-in native night mode. Using the Time of Day option can produce night/evening lighting, but at certain specific times the sky or lighting can look okay or ugly depending on the zone—experiment with different hours to find what looks best to you.
- **Remove Pedestrians / No NPCs:** This option has been removed for now because the game engine forces pedestrians to respawn again after 3-4 despawn attempts.
- **Future Updates:** This mod is actively maintained and will continue to receive updates and improvements in the future.

## Installation

1. Download the mod and extract `winmm.dll`.
2. Copy `winmm.dll` into your **Prototype 2** installation folder (the same folder containing `prototype2.exe`).
3. Launch the game normally.

## Controls

| Key | Action |
|---|---|
| `F5` or `Insert` | Open / close the mod menu |
| `Mouse` or `Arrows + Enter` | Navigate menu (`1`-`6` or `Q`/`E` switch tabs, `Esc` close) |
| `F6` | Toggle God Mode |
| `F7` | Enter / exit nearest car or tank (`W/S` throttle, `A/D` steer, `Space` brake, `Shift` boost) |
| `F8` | Toggle No Police / Disable Army |
| `F9` | Toggle No Vehicles (civilian + army + tanks) |
| `F11` | Toggle Photo Mode (Free Cam: `WASD` move, `Space/Ctrl` up/down, `RMB drag` or `Arrows` look, `Shift` fast) |
| `F12` | Capture lossless PNG screenshot to `Screenshots\` |

## Bug Reporting

If you encounter a crash or bug, please report it on Nexus Mods (https://www.nexusmods.com/profile/Itssensin/mods) and include:
1. `SensinPrototype2Mod.log` from your Prototype 2 game folder
2. Where you obtained the game (platform/store)
3. Your exact game version and what you were doing when the issue occurred
