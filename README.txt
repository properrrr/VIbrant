VIbrant - Emergency Lighting Enhancement by Proper
==================================================
Version 0.13.1 | Public release | Windows x64

VIbrant enhances emergency scenes with brighter red and blue environmental
lighting, native factory strobe patterns, and audible control feedback.
No VISE or ViceHook dependency required.

INSTALLATION
------------
1. Download the release ZIP.
2. Extract VIbrant.dll and VIbrant.ini into your game's mods folder.
3. Launch the game and enjoy!
Close the game before updating. Replace the old DLL and INI (back up custom
settings). Only one version of VIbrant should be installed. To uninstall,
close the game, remove the DLL and INI, then restart.

FEATURES
--------
- Wide, bright environmental illumination on roads, buildings and nearby vehicles.
- Native factory strobe pattern selection and remembered lights-only pattern.
- Full pursuit lighting with siren audio.
- Enhanced AI and parked emergency vehicle illumination.
- Electronic confirmation sound for pattern and siren-mode changes.
- Optimized single-emitter player lighting, distance-based AI lighting,
  cached vehicle queries and batched logging.
- Stock controller assignments retained; no new controller combinations.

CONTROLS
--------
Stock siren toggle: Off -> Lights only -> Pursuit -> Lights only -> Off.
END: Next supported factory pattern (lights only).
PAGE DOWN: Previous supported factory pattern (lights only).
The selected lights-only pattern is remembered for the session. Pursuit
requests factory pattern 1 when supported; the saved pattern is requested
again on return to lights only. Manual siren behavior is retained, with
optional pattern protection. Confirmation sounds play on verified keyboard
pattern changes and completed mode transitions, not manual blips.

CONFIGURATION
-------------
Edit VIbrant.ini and restart the game.
[Audio] PatternSound=1, ModeSound=1: set either to 0 to disable its tone.
[Lighting] IntensityPercent=800 (max 1200), RangeMeters=38,
AIEnabled=1, MaxAIVehicles=4, AIRangeMeters=80.
[Performance] PlayerEmitters=1: optimized combined light source. Set 2 for
the original split wash. AI uses a 32 m illumination radius and distance-
based emitter count by default. Reduce AI vehicle count or radius if needed.
An optional original-detail preset is in presets/VIbrant-Detail.ini.
Copy it as VIbrant.ini if you prefer the earlier lighting layout.

COMPATIBILITY AND KNOWN LIMITATIONS
----------------------------------
Designed for LarpCity / CNF and VODKA builds using the supported 1.0.2.1
Windows x64 game image. Not all VODKA variants or other versions are verified.
Avoid competing siren controllers and script hooks unless compatibility has
been confirmed. Optional manual-siren protection patches a checked code
branch; disable ProtectFromManualSiren in [FactoryPatterns] if necessary.
Supplemental illumination is not yet synchronized to individual factory LED
flashes. Custom air horns and replacement siren audio are not included.
Vehicle patterns and AI detection can vary. FPS gains are not guaranteed.
The confirmation tone is the original ST300 sound from Luxart Vehicle Control.
The original recording was tested in earlier development builds.
Routine diagnostics go to VIbrant.log; experimental phase capture is off.

FEEDBACK
--------
https://github.com/properrrr/VIbrant/issues
Include the mod version, game/launcher build, hardware, other mods,
reproduction steps and VIbrant.log (remove personal information).

CREDITS AND LICENSE
-------------------
Proper - Creator and maintainer.
Thanks to keiranross (Lightbar), VISE contributors, and
paulohenriquekavasouza (ViceNativeELS) for upstream code and research.
GPL-3.0. See LICENSE.txt, UPSTREAM.txt and the upstream license files.
Complete build source included in source/. ST300 confirmation tone from
Luxart Vehicle Control (GPL-3.0); upstream credits: Lt. Caine, TrevorBarns
and Faction. See source/AUDIO-NOTICE.txt for the source and attribution.
Building requires Python 3 and FFmpeg to convert source/On.ogg to PCM.
Unofficial fan mod; not affiliated with Rockstar Games or Take-Two.
