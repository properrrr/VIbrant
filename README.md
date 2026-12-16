<p align="center">
  <img src="assets/VIbrant-logo.png" alt="VIbrant emergency lighting" width="900">
</p>
<h1 align="center">VIbrant</h1>
<p align="center"><strong>Emergency Lighting Enhancement by Proper</strong></p>
<p align="center">Your lights. Your pattern. Your control.</p>
<p align="center">
  <a href="https://github.com/properrrr/VIbrant/releases/tag/v0.13.7"><img src="https://img.shields.io/badge/Recommended-v0.13.7-blue" alt="Recommended release v0.13.7"></a>
  <a href="https://github.com/properrrr/VIbrant/releases"><img src="https://img.shields.io/github/downloads/properrrr/VIbrant/total?label=Downloads" alt="Total downloads"></a>
  <a href="https://github.com/properrrr/VIbrant/stargazers"><img src="https://img.shields.io/github/stars/properrrr/VIbrant?label=Stars" alt="GitHub stars"></a>
  <a href="LICENSE.txt"><img src="https://img.shields.io/badge/License-GPL--3.0-blue" alt="GPL-3.0 license"></a>
</p>
<p align="center">Windows x64 · Game build 1.0.2.1</p>
<p align="center">
  <a href="https://github.com/properrrr/VIbrant/releases/tag/v0.13.7"><strong>Download previous stable release (v0.13.7)</strong></a> ·
  <a href="https://github.com/properrrr/VIbrant/issues">Report an issue</a>
</p>

VIbrant brings emergency scenes to life with customizable emergency flash patterns, synchronized red and blue environmental lighting, authentic audible feedback and a police-inspired siren controller. Designed for immersive patrol gameplay without an additional script extender.

**Inspired by real-world emergency lighting. Built for Vice City. Controlled by you.**

> [!WARNING]
> **v0.14.0 temporarily withdrawn pending a compatibility investigation.** Custom pattern names may appear without changing the actual vehicle lights on some installations. Please use [v0.13.7](https://github.com/properrrr/VIbrant/releases/tag/v0.13.7) in the meantime.

## 🚨 v0.14.0 — Pattern Control Update (temporarily withdrawn)

VIbrant is no longer limited to factory flash patterns. Take control of your emergency lighting in real time using your keyboard or Xbox controller.

- **15 custom flash patterns** — including sequences inspired by Whelen Engineering and Federal Signal.
- **DVI Ultra, Ultra 12 and DVI Sync** — smooth native fades and deliberate inner/outer hard-flash alternation.
- **Xbox pattern control** — cycle through patterns without reaching for your keyboard.
- **Synchronized environmental lighting** — red and blue world illumination follows the active hard-flash pattern, including dark intervals.
- **Expanded vehicle compatibility** — custom patterns tested on three police variants.
- **Performance improvements** — reduced background processing, optimized native DVI updates and configurable lighting detail.

[Read the v0.14.0 release notes (download on hold)](https://github.com/properrrr/VIbrant/releases/tag/v0.14.0)

## 🎮 Controls

With custom emergency lighting active, hold RB for approximately 350 ms, then press the corresponding D-pad direction.

| Input | Action |
| --- | --- |
| **RB + D-pad Right →** | Next custom pattern |
| **RB + D-pad Down ↓** | Previous custom pattern |
| **END** | Next pattern |
| **PAGE DOWN** | Previous pattern |
| Stock siren toggle | Off → Lights only → Pursuit → Lights only → Off |

Controller shortcuts read inputs without replacing the game's bindings; overlapping game actions may still occur. Custom pattern selection requires a compatible vehicle and the appropriate active lighting mode.

## Siren Controller Preview

<p align="center">
  <img src="assets/vibrant-siren-controller.webp" alt="VIbrant in-game siren controller in lights-only mode, pattern 1" width="318">
</p>
<p align="center"><em>Actual in-game HUD — lights-only mode with Pattern 1 selected (earlier version preview).</em></p>

The compact, equipment-inspired HUD includes a three-position slider, illuminated OFF / LIGHTS / PURSUIT indicators, a live pattern display and audible pattern confirmation. Visibility and auto-hide are configurable. Use **borderless or windowed mode** for HUD compatibility; the panel is a separate click-through overlay.

## 🚔 Tested Police Vehicles

| Vehicle | Custom patterns |
| --- | --- |
| Buffalo | ✅ Tested |
| Coquette | ✅ Tested |
| Stainer (Crown Victoria-style cruiser) | ✅ Tested |

> [!IMPORTANT]
> These are the only three police variants tested with v0.14.0 custom pattern control. Other vehicles may retain factory patterns. Pattern availability varies by lighting equipment.

## Features

- **Custom emergency lighting** — aggressive pursuit strobes, slower warning sequences, Crossfire, Amber Sweep (where equipped), and DVI-inspired patterns.
- **Enhanced environmental lighting** — adjustable intensity, range and spread on roads, buildings and surrounding objects.
- **Pursuit mode and pattern memory** — retain normal game siren controls and session pattern preferences.
- **Authentic audio feedback** — ST300 confirmation tone for supported pattern and mode changes.
- **Parked vehicle lighting and optional AI illumination** — supplemental AI lighting is off by default to prioritize FPS.
- **Standalone installation** — no VISE or ViceHook dependency.

Native DVI fade illumination uses an optional estimated synchronization setting, disabled by default. Full visor/rear deck synchronization and synchronization between separate vehicles are planned, not included features.

## 📦 Installation

1. While v0.14.0 is withdrawn, download the [v0.13.7 release ZIP](https://github.com/properrrr/VIbrant/releases/tag/v0.13.7) and follow its included instructions.
2. Close the game and back up your existing mod settings if updating.
3. Extract `VIbrant.dll` and `VIbrant.ini` into the game's `mods` folder, replacing previous versions.
4. Launch the game, enter a supported police vehicle and activate your emergency lights.

> [!NOTE]
> Use the updated INI included with the release. Only install one version at a time. The automatically generated GitHub source-code ZIP is not the installable mod.

The release includes `README.md` and an `Extras` folder with corresponding source and licensing materials. Players only need the DLL and INI in the mods folder.

## Configuration

Edit `VIbrant.ini` with the game closed. The included release INI documents available settings. The defaults prioritize performance.

| Option | Default |
| --- | --- |
| Environmental intensity | 800% |
| Player illumination radius | 38 m |
| Player emitters | 1 (combined setting) |
| AI illumination radius | 32 m |
| AI tracking range | 80 m |
| Maximum nearby AI vehicles | 4 |
| Supplemental AI lighting | Disabled |
| Estimated native DVI fade illumination | Disabled |
| Pattern confirmation sound | Enabled |
| Siren-mode confirmation sound | Enabled |

HUD visibility and auto-hide can be configured in the release INI. Set `PatternSound=0` or `ModeSound=0` in `[Audio]` to disable the respective tone. Actual lighting calls and performance depend on the selected pattern, settings and game engine.

## Compatibility

- Windows x64, supported game image **1.0.2.1**.
- v0.14.0 custom pattern testing was performed in **VODKA** by the maintainer.
- LarpCity / CNF was listed for earlier releases; v0.14.0 custom pattern compatibility there is not verified.
- Xbox controller and keyboard.
- Borderless or windowed mode for the HUD.

Avoid competing siren controllers or script hooks unless compatibility is confirmed. Performance varies by hardware, settings and other mods.

## 🚧 What's Next?

- [ ] **Front windshield visor synchronization** — integrate visor lights into the selected custom pattern.
- [ ] **Rear deck synchronization** — coordinate rear deck lights with the lightbar and visor.
- [ ] **Custom sirens** — introduce customizable emergency siren tones inspired by real-world systems.
- [ ] **Multi-vehicle synchronization** — coordinate flash patterns across separate emergency vehicles.
- [ ] **Expanded vehicle support** — bring custom patterns to more emergency vehicles.
- [ ] **Additional flash patterns** — expand Whelen and Federal Signal-inspired sequences.
- [ ] **Improved DVI lighting** — refine fade transitions and environmental synchronization.
- [ ] **Continued FPS optimization** — improve realism while minimizing performance impact.

These are planned areas of development, not features included in v0.14.0. VIbrant remains a pre-1.0 project.

## Feedback

Share your clips, favorite patterns and feature requests! Report bugs and suggestions through [GitHub Issues](https://github.com/properrrr/VIbrant/issues). Include your VIbrant version, game/launcher build, hardware, other mods, reproduction steps and `VIbrant.log` (remove private information before posting).

If you enjoy VIbrant, consider giving the repository a ⭐.

## Credits & license

**Proper** — Project creator and maintainer.

Thanks to [keiranross (Lightbar)](https://github.com/keiranross/lightbar), VISE contributors and [paulohenriquekavasouza (ViceNativeELS)](https://github.com/paulohenriquekavasouza/vicenativeels) for upstream research and code.

**Audio credit:** Original ST300 confirmation tone from [Luxart Vehicle Control](https://github.com/TrevorBarns/luxart-vehicle-control). Upstream credits: Lt. Caine, TrevorBarns and Faction. See the [audio notice](source/AUDIO-NOTICE.txt) for provenance and additional attribution.

VIbrant is licensed under [GPL-3.0](LICENSE.txt). See [UPSTREAM.txt](UPSTREAM.txt), [VISE-LICENSE.txt](VISE-LICENSE.txt) and [VICENATIVEELS-LICENSE.txt](VICENATIVEELS-LICENSE.txt). The installable release packages include corresponding source in Extras; the repository's main-branch source is pending synchronization with the HUD updates. Building the embedded audio requires Python 3 and FFmpeg.

Unofficial fan mod; not affiliated with or endorsed by Rockstar Games, Take-Two, Whelen Engineering, Federal Signal or any siren equipment manufacturer. Pattern names and sequences are inspired by real-world equipment, not official manufacturer presets. No game executable or game assets included.

**Light up Vice City your way.**

## PortWatch verification

portwatch-verify-8m9ss7mkicoe
