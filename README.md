<p align="center">
  <img src="assets/VIbrant-logo.png" alt="VIbrant — red and blue emergency lighting" width="900">
</p>

<h1 align="center">VIbrant</h1>
<p align="center"><strong>Emergency Lighting Enhancement by Proper</strong></p>
<p align="center">v0.12.5 Public Beta · Windows x64 · Game build 1.0.2.1</p>

VIbrant is an unofficial standalone emergency lighting enhancement focused on brighter, wider red and blue environmental illumination. Bring emergency scenes to life with lighting on roads, buildings and nearby vehicles, alongside native factory flash-pattern selection.

## Features

- Enhanced red and blue environmental lighting with configurable brightness and range.
- Native factory strobe pattern selection.
- Full pursuit lighting and a remembered lights-only pattern.
- Supplemental illumination for nearby AI emergency vehicles.
- Parked cruiser lighting and engine retention.
- Stock Xbox controller controls, with no additional controller combinations.
- Optimized vehicle queries and bounded AI tracking.
- No VISE or ViceHook dependency.

## Download & installation

1. Download the latest public beta ZIP from the **Releases** section of this repository (not the automatically generated source-code ZIP).
2. Extract `VIbrant.dll` and `VIbrant.ini` into your game's `mods` folder.
3. Launch the game and enjoy!

Close the game before updating or removing the mod. Avoid loading competing siren controllers or script hooks unless compatibility is confirmed.

## Compatibility

- LarpCity / CNF builds
- VODKA builds
- Xbox controller and keyboard support

Designed for the supported game image of build **1.0.2.1**. VODKA compatibility has not been independently verified across every build. Other game versions may not work.

## Controls

| Input | Function |
| --- | --- |
| Stock siren toggle | Lights only → pursuit → lights only → off |
| End | Next supported factory pattern (lights only) |
| Page Down | Previous supported factory pattern (lights only) |
| L3 | Stock manual siren; optional experimental pattern protection |

Pattern selection is session-only. The startup selection is configured in `VIbrant.ini`.

## Configuration

The default environmental intensity is 800%, with a 38 m illumination range. Up to four nearby AI emergency vehicles are tracked within 100 m. Adjust `IntensityPercent` (up to 1200) and `MaxAIVehicles` in `VIbrant.ini` to suit your system. Restart the game after editing settings.

## Public beta notes

Exact environmental synchronization with individual factory LEDs is not implemented yet. Earlier development builds were tested on one system; the latest bounded pursuit-to-lights-only pattern restoration fix still needs in-game verification. Vehicle-specific patterns and AI detection can vary, and FPS gains are not guaranteed. The optional manual-siren protection is experimental; set `ProtectFromManualSiren=0` and restart if it causes problems. The optional timing research capture is disabled by default.

## Feedback

Use **Issues** to report bugs or request features. Include your game/launcher build, mod version, steps to reproduce, hardware, other installed mods and `VIbrant.log` (remove private information before posting). See [README.txt](README.txt) for further usage notes and [TECHNICAL-NOTES.txt](TECHNICAL-NOTES.txt) for implementation details.

## Credits & license

**Proper** — Project creator and maintainer.

Thanks to [keiranross (Lightbar)](https://github.com/keiranross/lightbar), VISE contributors, and [paulohenriquekavasouza (ViceNativeELS)](https://github.com/paulohenriquekavasouza/vicenativeels) for upstream code and research.

VIbrant is licensed under [GPL-3.0](LICENSE.txt). See [UPSTREAM.txt](UPSTREAM.txt), [VISE-LICENSE.txt](VISE-LICENSE.txt) and [VICENATIVEELS-LICENSE.txt](VICENATIVEELS-LICENSE.txt) for attribution and upstream notices. Build source is in `source/`.

Unofficial fan mod. Not affiliated with or endorsed by Rockstar Games or Take-Two. No game executable or game assets included.
