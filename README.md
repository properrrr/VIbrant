<p align="center">
  <img src="assets/VIbrant-logo.png" alt="VIbrant emergency lighting" width="900">
</p>
<h1 align="center">VIbrant</h1>
<p align="center"><strong>Emergency Lighting Enhancement by Proper</strong></p>
<p align="center">Windows x64 · Game build 1.0.2.1</p>
<p align="center">
  <a href="https://github.com/properrrr/VIbrant/releases/latest"><strong>Download latest release</strong></a> ·
  <a href="https://github.com/properrrr/VIbrant/issues">Report an issue</a>
</p>

VIbrant brings emergency scenes to life with enhanced red and blue environmental lighting, native emergency strobe control, authentic audible feedback and a realistic police-inspired siren controller. Designed for immersive patrol gameplay without an additional script extender.

## Siren Controller Preview

<p align="center">
  <img src="assets/vibrant-siren-controller.webp" alt="VIbrant in-game siren controller in lights-only mode, pattern 1" width="318">
</p>
<p align="center"><em>Actual in-game HUD — lights-only mode with Pattern 1 selected.</em></p>

## v0.13.7 — Responsive Controller & Vehicle Detection

- Manual END / PAGE DOWN pattern requests no longer wait for the former 250 ms settling delay.
- Faster 12 ms keyboard polling and immediate initial pattern confirmation checks.
- More responsive 16 ms active HUD refresh and improved recovery of hidden overlays.
- Faster player emergency-vehicle reclassification, including vehicles entered from NPCs.
- Preserves the v0.13.6 HUD stability fixes, original ST300 audio, lighting settings and controller appearance.

All 19 offline test programs passed. The maintainer reports improved in-game behavior in VODKA. Actual response time depends on the game engine; other builds remain unverified. See [Releases](https://github.com/properrrr/VIbrant/releases) for the currently published download.

## Siren Controller (introduced in v0.13.5)

Introducing the **VIbrant Siren Controller**, a compact equipment-inspired HUD in the bottom-right corner of the screen.

- Realistic three-position mechanical slider with illuminated OFF, LIGHTS and PURSUIT indicators.
- Live strobe pattern display and backlit END / PAGE DOWN key indicators.
- Automatic visibility when driving emergency vehicles.
- Configurable HUD visibility and auto-hide timer.
- Cleaner release package with only the essential installation files at the top level.

Use **borderless or windowed mode** for HUD compatibility. The panel is a separate click-through status overlay; continue using the normal game controls.

[View v0.13.5 release notes](https://github.com/properrrr/VIbrant/releases/tag/v0.13.5)

## Features

- **Enhanced environmental lighting** — wider red and blue illumination on roads, buildings and nearby vehicles, with adjustable intensity and range.
- **Native strobe selection** — cycle supported factory patterns without replacing their original flash sequences.
- **Pursuit mode and pattern memory** — return to your preferred lights-only pattern after pursuit.
- **Authentic audio feedback** — original ST300 confirmation tone for successful pattern changes and siren-mode transitions.
- **AI and parked vehicle lighting** — enhanced illumination for nearby AI cruisers and your parked emergency vehicle.
- **Performance optimized** — combined player light source, distance-based AI lighting, cached vehicle queries and batched logging.
- **Standalone and controller friendly** — no VISE or ViceHook dependency, and no additional Xbox controller combinations.

## Installation

1. Download the latest **VIbrant release ZIP** from [Releases](https://github.com/properrrr/VIbrant/releases/latest).
2. Close the game and back up your existing mod settings if updating.
3. Extract `VIbrant.dll` and `VIbrant.ini` into the game's `mods` folder.
4. Launch the game and enjoy!

The release ZIP also contains `README.txt` and an `Extras` folder for source code, licenses, credits, presets and other development files. You do not need to copy Extras into the mods folder.

Only install one version at a time. The automatically generated GitHub source-code ZIP is not the installable mod.

## Controls

| Input | Action |
| --- | --- |
| Stock siren toggle | Off → Lights only → Pursuit → Lights only → Off |
| END | Next supported factory pattern (lights-only mode) |
| PAGE DOWN | Previous supported factory pattern (lights-only mode) |

Your selected lights-only pattern is remembered during the session. The INI sets the initial preference. Stock manual siren behavior is retained with optional pattern protection.

## Configuration

Edit `VIbrant.ini` with the game closed. The default settings prioritize performance.

| Option | Default |
| --- | --- |
| Environmental intensity | 800% (adjustable up to 1200%) |
| Player illumination radius | 38 m |
| Player emitters | 1 combined |
| AI illumination radius | 32 m |
| AI tracking range | 80 m |
| Maximum nearby AI vehicles | 4 |
| Pattern confirmation sound | Enabled |
| Siren-mode confirmation sound | Enabled |

HUD visibility and auto-hide can be configured in the release INI. Set `PatternSound=0` or `ModeSound=0` in `[Audio]` to disable the respective tone. For the earlier split-light layout, set `PlayerEmitters=2` or use the original-detail preset included in Extras.

## Compatibility

- VODKA
- LarpCity / CNF
- Windows x64, supported game image **1.0.2.1**
- Xbox controller and keyboard
- Borderless or windowed mode for the siren controller HUD

The controller has been tested in-game by the maintainer. Not all launcher variants or other game builds have been verified. Avoid competing siren controllers or script hooks unless compatibility is confirmed.

## Development

VIbrant remains a pre-1.0 project. Planned areas of investigation include improved daytime lightbar emissive visibility, more accurate LED-to-environment synchronization and custom emergency audio. These are not included features of v0.13.7. Lighting behavior and performance may vary by vehicle, game build and hardware.

## Feedback

Report bugs and suggestions through [GitHub Issues](https://github.com/properrrr/VIbrant/issues). Include your VIbrant version, game/launcher build, hardware, other mods, reproduction steps and `VIbrant.log` (remove private information before posting).

## Credits & license

**Proper** — Project creator and maintainer.

Thanks to [keiranross (Lightbar)](https://github.com/keiranross/lightbar), VISE contributors and [paulohenriquekavasouza (ViceNativeELS)](https://github.com/paulohenriquekavasouza/vicenativeels) for upstream research and code.

**Audio credit:** Original ST300 confirmation tone from [Luxart Vehicle Control](https://github.com/TrevorBarns/luxart-vehicle-control). Upstream credits: Lt. Caine, TrevorBarns and Faction. See the [audio notice](source/AUDIO-NOTICE.txt) for provenance and additional attribution.

VIbrant is licensed under [GPL-3.0](LICENSE.txt). See [UPSTREAM.txt](UPSTREAM.txt), [VISE-LICENSE.txt](VISE-LICENSE.txt) and [VICENATIVEELS-LICENSE.txt](VICENATIVEELS-LICENSE.txt). The installable release packages include corresponding source in Extras; the repository's main-branch source is pending synchronization with the HUD updates. Building the embedded audio requires Python 3 and FFmpeg.

Unofficial fan mod; not affiliated with or endorsed by Rockstar Games, Take-Two or any siren equipment manufacturer. No game executable or game assets included.

## PortWatch verification

portwatch-verify-8m9ss7mkicoe
