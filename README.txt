VIbrant - Emergency Lighting Enhancement by Proper
==================================================

Logo: assets/VIbrant-logo.png

v0.12.5 Public Beta | LarpCity / CNF & VODKA | Game build 1.0.2.1 | Windows x64

An unofficial standalone emergency lighting enhancement with brighter, wider red and blue environmental illumination, native factory flash pattern selection and support for nearby AI emergency vehicles.

Installation
------------

1. Download the latest VIbrant release.
2. Extract VIbrant.dll and VIbrant.ini into your game's mods folder.
3. Launch the game and enjoy!

No VISE or ViceHook dependency required.

Close the game before replacing files, and avoid running competing siren-controller or script-hook mods unless compatibility is confirmed.

Compatibility
-------------

- LarpCity / CNF builds
- VODKA builds
- Xbox controller and keyboard support

Designed for game build 1.0.2.1 and requires the supported game image. Compatibility with other versions may vary; VODKA compatibility has not been independently verified for every build.

Controls
--------

Stock siren toggle: Lights only -> pursuit (lights + siren) -> lights only -> off
End: Next supported factory pattern in lights-only mode
Page Down: Previous supported factory pattern in lights-only mode
L3: Stock manual siren; optional experimental pattern protection

No extra Xbox controller bindings, live environmental toggle or supplemental pattern hotkeys. Pattern preference is session-only; the INI sets the startup preference. Pursuit requests factory pattern 1 where supported. The return to lights-only requests the saved pattern with bounded readback checks.

Configuration
-------------

Default base intensity 800%, blue multiplier 104%, illumination range 38 m. Up to four nearby AI emergency vehicles are tracked within 100 m. Set IntensityPercent (maximum 1200) or reduce MaxAIVehicles for performance. AIEnabled=0 disables AI supplemental lighting. ProtectFromManualSiren=0 disables the experimental byte-checked manual-siren guard. LightsOnly=0 in [FactoryPatterns] leaves factory lights-only selection to the game. Restart after changes.

Beta limitations
----------------

- Supplemental illumination is not yet synchronized to actual individual factory LED flashes.
- Earlier development builds were tested on one system, including native pattern selection and AI illumination. The latest bounded pursuit-to-lights-only restoration fix still needs live-game verification. No broad compatibility or FPS guarantee.
- Vehicle-specific patterns may differ or be unavailable; nearby AI vehicles may be missed. The manual-siren guard is an experimental shared-process code patch. Avoid competing siren controllers. If behavior is abnormal, close the game, disable the guard or remove the mod, then restart.
- Optional timing research capture is disabled by default. Routine diagnostic logs remain available for bug reports.

Feedback
--------

Include game/launcher build, mod version, reproduction steps, hardware, other installed mods, and VIbrant.log. Avoid posting private filesystem information or personal details.

License and credits
-------------------

Proper - VIbrant project creator and maintainer.

GPL-3.0; complete build source is included in source/. See LICENSE.txt, UPSTREAM.txt, VISE-LICENSE.txt, and VICENATIVEELS-LICENSE.txt for upstream notices and attribution. Thanks to keiranross (Lightbar), VISE contributors, and paulohenriquekavasouza (ViceNativeELS) for upstream research and code. See TECHNICAL-NOTES.txt for technical details and caveats.

Unofficial fan mod; not affiliated with or endorsed by Rockstar Games or Take-Two. No game assets or game executable included.
