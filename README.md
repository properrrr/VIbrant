<p align="center">
  <img src="assets/VIbrant-logo.png" alt="VIbrant emergency lighting" width="900">
</p>
<h1 align="center">VIbrant</h1>
<p align="center"><strong>Emergency Lighting Enhancement by Proper</strong></p>
<p align="center">v0.13.1 · Windows x64 · Game build 1.0.2.1</p>
<p align="center"><a href="https://github.com/properrrr/VIbrant/releases"><strong>Download VIbrant</strong></a> · <a href="https://github.com/properrrr/VIbrant/issues">Report an issue</a></p>

VIbrant brings emergency scenes to life with brighter, wider red and blue environmental illumination. Light up streets, buildings and surrounding vehicles with configurable lighting, native strobe selection and audible control feedback — without an additional script extender.

## Features

- **Enhanced environmental lighting** — wide red and blue illumination with adjustable intensity and range.
- **Native strobe control** — cycle supported factory patterns with End and Page Down.
- **Pursuit mode & pattern memory** — full pursuit lighting with the siren active; return to your preferred lights-only pattern afterward.
- **Audible feedback** — a short electronic confirmation tone for successful pattern changes and completed siren-mode transitions.
- **AI & parked vehicle lighting** — enhanced emergency lighting for nearby AI cruisers and your parked cruiser.
- **Performance optimized** — combined player light source, distance-based AI lighting, cached vehicle queries and batched logging.
- **Standalone & controller friendly** — no VISE or ViceHook dependency and no extra Xbox controller combinations.

## Installation

1. Download the latest `VIbrant` release ZIP from [Releases](https://github.com/properrrr/VIbrant/releases).
2. Extract `VIbrant.dll` and `VIbrant.ini` into your game's `mods` folder.
3. Launch the game and enjoy!

Close the game before updating. Replace the existing DLL and INI, backing up custom settings first. Do not install two versions at once. The automatically generated source-code ZIP is not the installable mod.

## Controls

| Input | Function |
| --- | --- |
| Stock siren toggle | Off → lights only → pursuit → lights only → off |
| End | Next supported factory pattern (lights only) |
| Page Down | Previous supported factory pattern (lights only) |

The selected lights-only pattern is remembered during the session. The INI sets the initial preference. The stock manual siren is retained with optional pattern protection.

## Configuration

Edit `VIbrant.ini` and restart the game. Defaults prioritize performance.

| Option | Default |
| --- | --- |
| Environmental intensity | 800% (configurable up to 1200%) |
| Player illumination radius | 38 m |
| Player emitters | 1 combined |
| AI illumination radius | 32 m |
| AI tracking range | 80 m |
| Maximum nearby AI vehicles | 4 |
| Pattern confirmation sound | Enabled |
| Siren-mode confirmation sound | Enabled |

Set `PatternSound=0` or `ModeSound=0` in `[Audio]` to disable the respective sound. For the earlier split-light layout, set `PlayerEmitters=2` or use the included original-detail preset. See [README.txt](README.txt) for further configuration details.

## Compatibility

- LarpCity / CNF builds
- VODKA builds
- Xbox controller and keyboard support

Designed for the supported game image of build **1.0.2.1**. Not every VODKA variant or other game version has been verified. Avoid competing siren controllers or script hooks unless compatibility is confirmed.

## Release notes & development

v0.13.1 restores the original ST300 confirmation tone from Luxart Vehicle Control for both factory-pattern selection and siren-mode transitions. Lighting and performance settings are unchanged. Exact LED-to-environment synchronization and custom air horns are future work, not included features. Pattern restoration, vehicle-specific behavior, compatibility and FPS can vary; the updated package still needs an in-game smoke test. Experimental phase capture is disabled by default. This remains a pre-1.0 community-tested release.

## Feedback

Please use [Issues](https://github.com/properrrr/VIbrant/issues) for bug reports and suggestions. Include game/launcher build, mod version, hardware, other mods, steps to reproduce and `VIbrant.log` (remove private information before posting).

## Credits & license

**Proper** — Project creator and maintainer.

Thanks to [keiranross (Lightbar)](https://github.com/keiranross/lightbar), VISE contributors and [paulohenriquekavasouza (ViceNativeELS)](https://github.com/paulohenriquekavasouza/vicenativeels) for upstream research and code.

VIbrant is licensed under [GPL-3.0](LICENSE.txt). See [UPSTREAM.txt](UPSTREAM.txt), [VISE-LICENSE.txt](VISE-LICENSE.txt) and [VICENATIVEELS-LICENSE.txt](VICENATIVEELS-LICENSE.txt). Complete build source is in `source/`; technical details are in [TECHNICAL-NOTES.txt](TECHNICAL-NOTES.txt).

**Audio credit:** ST300 confirmation tone from [Luxart Vehicle Control](https://github.com/TrevorBarns/luxart-vehicle-control) (GPL-3.0). Upstream credits: Lt. Caine, TrevorBarns and Faction. See [audio notice](source/AUDIO-NOTICE.txt). Building requires Python 3 and FFmpeg to generate the PCM header from the included original OGG.

Unofficial fan mod; not affiliated with or endorsed by Rockstar Games or Take-Two. No game executable or game assets included.

## PortWatch verification

portwatch-verify-8m9ss7mkicoe
