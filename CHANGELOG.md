# VIbrant v0.13.6 — HUD Visibility Hotfix

- Atomically publish HUD state and heartbeat to prevent inconsistent reads.
- Keep last valid display for up to 500 ms after brief driver detection loss.
- Allow up to 3 seconds for an accepted hook update, with immediate hide on reported fault.
- Reassert click-through topmost position on changes and every 500 ms.
- No lighting, sound, control or appearance changes.
- Unit-tested; live-game validation pending.

# VIbrant v0.13.5 — Siren Controller Update

- Realistic compact 320 x 124 siren-controller HUD with mode and pattern status.
- Mechanical slider, illuminated mode indicators and backlit pattern key hints.
- Original equipment-inspired VIbrant branding; configurable visibility and auto-hide.
- Cleaner release ZIP with source and license files in Extras.

# VIbrant v0.13.1 — Audio Update

- Restored the original Luxart ST300 confirmation tone for pattern and siren-mode changes.
- Added original OGG source and upstream attribution.
- Lighting, controls and performance settings unchanged.
- No air horn or custom siren experiments included.

# VIbrant v0.13.0 — Performance & Audio Update

Emergency Lighting Enhancement by Proper

This release consolidates the optimized environmental lighting system with audible control feedback, while preserving native emergency strobe selection and the original controller assignments.

## What's new since v0.12.5
- Performance-focused combined player light source and distance-based AI illumination.
- Reduced repeated vehicle queries, AI scan overhead and diagnostic writes.
- Electronic confirmation sound on successful END / PAGE DOWN pattern changes.
- Confirmation sound on completed lights-only, pursuit, return and off transitions.
- Independently configurable pattern and mode sounds in VIbrant.ini.
- Optional original-detail lighting preset.

## Installation
1. Download **VIbrant-v0.13.0.zip** below (not Source code.zip).
2. With the game closed, extract VIbrant.dll and VIbrant.ini into your mods folder, replacing the previous version.
3. Launch the game and enjoy!

## Compatibility
LarpCity / CNF and VODKA builds using the supported game image of 1.0.2.1; other builds may vary. No VISE or ViceHook required.

## Notes
The public package uses an original synthesized confirmation tone. Custom air horns and exact synchronization with individual factory LEDs are not included. Performance and compatibility can vary; this is a pre-1.0 release and the public audio variant needs a live-game smoke test. Please report feedback via Issues.

Developed by **Proper**. Upstream credits and licenses included.
