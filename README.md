<p align="center">
  <img src="assets/VIbrant-banner-proper.png" alt="VIbrant by Proper — Emergency Lighting Enhancement" width="900">
</p>
<h1 align="center">VIbrant</h1>
<p align="center"><strong>Emergency Lighting Enhancement by Proper</strong></p>
<p align="center">Your lights. Your pattern. Your control.</p>
<p align="center">
  <a href="https://github.com/letilav0/VISE/releases"><img src="https://img.shields.io/badge/VISE-Required%20from%20v0.14.1-blue" alt="VISE required from v0.14.1"></a>
  <a href="https://github.com/properrrr/VIbrant/releases"><img src="https://img.shields.io/github/downloads/properrrr/VIbrant/total?label=Downloads" alt="Total downloads"></a>
  <a href="https://github.com/properrrr/VIbrant/stargazers"><img src="https://img.shields.io/github/stars/properrrr/VIbrant?label=Stars" alt="GitHub stars"></a>
  <a href="LICENSE.txt"><img src="https://img.shields.io/badge/License-GPL--3.0-blue" alt="GPL-3.0 license"></a>
</p>
<p align="center">Windows x64 · Game build 1.0.2.1 · VISE integration</p>
<p align="center">
  <a href="https://github.com/properrrr/VIbrant/releases"><strong>Releases</strong></a> ·
  <a href="https://github.com/properrrr/VIbrant/issues">Report an issue</a>
</p>

> [!WARNING]
> **Turn off Ray Reconstruction for the clearest strobes**
>
> Until we find a fix, we recommend turning off **Ray Reconstruction** in **VODKA → Settings → Graphics**. You can leave DLSS upscaling and Frame Generation enabled.
>
> With Ray Reconstruction on, flashes may smear together or appear slower when the camera is still and faster when it moves. We've also seen this with factory emergency lights while VIbrant is disabled.

> [!IMPORTANT]
> **Remove the standalone Make Way script before installing VIbrant.**
>
> VIbrant now includes [Make Way](https://github.com/nilszh/make-way) by nilszh. Running both versions can give traffic conflicting instructions. Traffic yields in **Pursuit** mode with lights and siren active. **Lights Only** leaves traffic alone.

VIbrant brings emergency scenes to life with customizable emergency flash patterns, synchronized red and blue environmental lighting, authentic audible feedback and a police-inspired siren controller. Designed for immersive patrol gameplay. New builds use VISE for reliable game updates and native calls.

**Inspired by real-world emergency lighting. Built for Vice City. Controlled by you.**

> [!IMPORTANT]
> **VISE is required for VIbrant v0.14.1 and newer.** It provides the game updates that keep the controller HUD, flash timing and environmental lighting in sync.
>
> The old standalone v0.14.0 remains withdrawn. Do not combine the legacy DLL with the new ASI.

## Choose your version

| Version | VISE required? | Best for |
| --- | --- | --- |
| **[v0.15.9 — Private Lightbars & Montagne Support](https://github.com/properrrr/VIbrant/releases)** | Yes | Private lightbars, Montagne support, positional sirens and pursuit traffic |
| **[v0.13.7 — Standalone](https://github.com/properrrr/VIbrant/releases/tag/v0.13.7)** | **No** | Easy drag-and-drop installation, original in-game flash patterns, enhanced environmental lighting and siren controller |

> [!TIP]
> **Prefer the original in-game patterns? No VISE needed!** [Download VIbrant v0.13.7](https://github.com/properrrr/VIbrant/releases/tag/v0.13.7) and simply extract `VIbrant.dll` and `VIbrant.ini` into your game's `mods` folder. This standalone edition keeps the factory flash patterns while providing VIbrant's lighting enhancements and siren controller. Use the installable release ZIP, not the source-code archive. This is an older release and does not include the new custom patterns or subsequent fixes.

## 🚨 v0.15.9 — Private Lightbars & Montagne Support

- **Private lightbars** let supported cruisers keep their custom patterns near AI police. VIbrant leaves factory playback in place when it can’t safely separate the lights.
- **Police Montagne** now supports custom roof flashes, including on compatible AI cruisers you take over. On the verified 47-row setup, the push bar and rear deck follow the pattern while the visor keeps its DVI timing.
- **Preset compatibility** improves on the Stanier and Sheriff Bison 1800 preset 2. The Lowline can now use private lighting on both primary and alternate layouts.
- **Performance** improvements reduce repeated memory checks during lightbar selection, nearby vehicle scans and Make Way traffic checks. Flash timing and controls are unchanged.

Choose **VIbrant-v0.15.9.zip** on [GitHub Releases](https://github.com/properrrr/VIbrant/releases) when available. The separate source ZIP is for developers.

## 🚨 v0.15.8 — Spatial Audio & Traffic Update

- **360° siren audio** — Custom tones and the airhorn come from the center of your vehicle. Rotate the camera to hear the stereo position change. Move farther away and the volume fades.
- **Clearer tones** — All four sirens have been balanced. Alt Sweep and Police Warning have brighter highs while keeping their original loop timing.
- **Pursuit traffic** — Drivers ahead can pull aside, oncoming vehicles can slow down and crossing traffic can brake. VIbrant skips emergency vehicles and mission traffic.
- **AI strobe safeguard** — When another active vehicle shares your lightbar data, your roof lights may temporarily switch to factory flashes. This may reduce frozen AI strobes, though some cases remain unconfirmed.

## 🚨 v0.15.7 — Native Burst & Performance Update (RP109)

**Maintainer-tested release build.** Check [GitHub Releases](https://github.com/properrrr/VIbrant/releases) for the latest published download.

- **Realistic native-engine bursts** on W Split, Crossfire, W Comet and W Action.
- **Corrected flash sequencing** for W SigAlert, W Double, Amber Sweep, FS Legend, FS Quad75, FS Triple90, FS Double120 and FS Double 80. These retain scripted timing to avoid missing emitters.
- **Refined DVI patterns:** deliberate inner/outer alternation in DVI Sync and slower native DVI Ultra / Ultra 12 curves.
- **Performance improvements:** fewer redundant native queries and a 30 m supplemental illumination range cap for the eight restored scripted patterns.
- **Four custom siren tones:** Wail, Sweep, Alt Sweep and Police Warning.
- **Responsive sustained police airhorn:** hold L3 for the horn; release to resume the selected siren during pursuit.
- **VIbrant by Proper** controller branding, existing HUD, rear deck synchronization and Sheriff Bison preset 2 support retained.

The clean installable ZIP contains the ASI, INI, five selected audio recordings, credits and licenses. Corresponding GPL-3.0 source and build scripts are provided separately. The exact RP109 ASI was tested in-game by the maintainer; 59 offline test programs passed. FPS gains vary by vehicle and hardware. Full native burst coverage and game-native positional audio remain in development.

## 🚨 v0.15.6 — Sheriff Bison Update (RP92)

**Maintainer-tested build prepared for release.** Check [GitHub Releases](https://github.com/properrrr/VIbrant/releases) for availability.

- **First community-requested vehicle expansion:** Sheriff Bravado Bison 1800, Sheriff Department livery (vehicle preset 2).
- **Corrected front and rear center lightbar synchronization** with custom flash patterns, verified in-game by the maintainer.
- **Equipment-gated vehicle detection:** fallback for eligible Sheriff Bison vehicles not classified as emergency vehicles, including eligible personal vehicles. Personal registration handling has not yet been independently verified.
- Retains existing custom patterns, rear deck synchronization, environmental lighting, HUD, sirens, controls and FPS optimizations.
- Tested configuration: VODKA, VISE 0.8.0, game build 1.0.2.1. The exact RP92 ASI is preserved; 54 offline tests passed during development.

The clean installable ZIP includes the ASI, INI, four audio recordings, installation instructions, credits and licenses. Corresponding source and build scripts are provided in a separate source archive. Experimental positional audio is not included; stable stereo audio is retained.

## 🚨 v0.15.5 — Custom Sirens & Illuminated HUD (RP86)

**[Download VIbrant v0.15.5](https://github.com/properrrr/VIbrant/releases/download/0.15.5/VIbrant-v0.15.5.zip)** · [Release notes](https://github.com/properrrr/VIbrant/releases/tag/0.15.5)

- **Custom sirens:** Wail, Sweep and Alt Sweep with real-time tone selection.
- **Sustained FS SSP OLT airhorn:** hold the left thumbstick (L3) for horn; release to resume the selected siren in pursuit.
- **Illuminated 400×174 siren controller:** active siren and horn buttons, original three-stage slider and flash pattern display.
- **Stereo audio depth:** pre-rendered reflections, configurable reverb and independent siren and airhorn volume.
- **Performance pass:** optimized guarded lighting writes and companion-bank processing while preserving pattern timing and rear deck synchronization.
- **Alt-Tab audio handling:** custom audio is suspended in the background while retaining stock-siren mute ownership during valid pursuit callbacks.

The installable release includes the tested Windows x64 ASI, INI, four selected audio recordings, source and credits. The maintainer confirmed the private build works in-game; 50 offline tests passed during development. Audio is local stereo, not game-native positional audio. Front visor lights still flash together; independent synchronization remains in development.

## v0.14.3 — Deck Light Sync (RP78)

- **Rear deck synchronization** — rear deck emergency lights follow custom lightbar patterns, confirmed in-game on the Stanier.
- **Auxiliary lighting integration** — front visor lights currently flash together; independent left/right control remains in development.
- Retains custom DVI patterns, siren controller HUD, Xbox controls and experimental stolen cruiser support.
- The full installable ZIP includes both `plugins/VIbrant.asi` and `plugins/VIbrant.ini`.

[Check GitHub Releases for v0.14.3](https://github.com/properrrr/VIbrant/releases). Other vehicle auxiliary configurations require further testing. The tested RP78 binary is unchanged and reports `0.14.2-rp78-vise` internally.

## v0.14.2 — Livery & Stability Update (RP75)

**Release package prepared; check [GitHub Releases](https://github.com/properrrr/VIbrant/releases) for availability.**

> [!WARNING]
> **VIbrant is still in active development.** Most of the issues reported during recent testing have been addressed, but some bugs may still arise, especially when repeatedly spawning vehicles, switching cruisers or using different lighting configurations. We're actively working on fixes and adding support for more police vehicles. Please report any issues with your `plugins/VIbrant.log`.

VIbrant is no longer limited to factory flash patterns. Take control of your emergency lighting in real time using your keyboard or Xbox controller.

- **15 custom flash patterns** — including sequences inspired by Whelen Engineering and Federal Signal.
- **DVI Ultra, Ultra 12 and DVI Sync** — smooth native fades and deliberate inner/outer hard-flash alternation.
- **Xbox pattern control** — cycle through patterns without reaching for your keyboard.
- **Synchronized environmental lighting** — red and blue world illumination follows the active hard-flash pattern, including dark intervals.
- **Vapid Lowline Police — improved livery compatibility** — automatically selects among captured primary and alternate lighting configurations after preset changes, light cycling and pursuit transitions.
- **Livery recovery** — revalidates changed lighting carriers and restores the selected compatible pattern when possible.
- **Performance improvements** — reduced background processing, optimized native DVI updates and configurable lighting detail.

- **VISE-native integration** — uses the SDK’s script-tick and native invocation interfaces instead of the standalone hook.
- **Parked pattern retention** — supported nearby cruisers retain their selected custom pattern when the player exits and reenters, while emergency lights remain active.
- **Vehicle handoff and pattern recovery** — safely validates the next cruiser and can recover an exact previously recorded VIbrant lighting payload after a vehicle despawns. Unresolved live carriers are isolated; genuine restore-write failures retain a safety stop.
- **Improved pattern memory** — preserves the selected preset across compatible cruisers, including temporary fallback for Amber Sweep on Coquette and interrupted pattern selections.
- **Stolen police cruiser support (experimental)** — recognizes the four mapped models even if emergency classification fails, subject to driver-seat and exact lighting-layout validation.
- **Alt-Tab recovery** — retains guarded custom playback while game updates continue, suspends shortcuts outside the game, and revalidates on return.
- **Simpler diagnostics** — `VIbrant.log` is written alongside the plugin (temporary-directory fallback if needed).

RP75 passed 42 offline test executables during development. The maintainer confirmed the Lowline livery fix in-game. Additional variants, overlapping lighting groups and long-session behavior remain under testing. Universal compatibility and FPS improvements are not guaranteed. The v0.14.2 package preserves the exact tested RP75 ASI; its log identifies it as `0.14.1-rp75-vise`.

## 🎮 Controls

With custom emergency lighting active, hold RB for approximately 350 ms, then press the corresponding D-pad direction.

| Input | Action |
| --- | --- |
| **RB + D-pad Right →** | Next custom pattern |
| **RB + D-pad Down ↓** | Previous custom pattern |
| **RB + D-pad Left ←** | Cycle Wail, Sweep, Alt Sweep and Police Warning in pursuit |
| **Hold L3 (left thumbstick click)** | Custom airhorn |
| **CTRL + F7** | Cycle custom sirens in pursuit |
| **CTRL + F8** | Toggle stock/custom siren during pursuit (also HUD refresh shortcut) |
| **END** | Next pattern |
| **PAGE DOWN** | Previous pattern |
| Stock siren toggle | Off → Lights only → Pursuit → Lights only → Off |

Controller shortcuts read inputs without replacing the game's bindings; overlapping game actions may still occur. Custom pattern selection requires a compatible vehicle and the appropriate active lighting mode.

## Siren Controller Preview

<p align="center">
  <img src="assets/vibrant-controller-v0159.webp" alt="VIbrant by Proper controller with Lights mode active and W Double selected" width="400">
</p>
<p align="center"><em>Actual in-game HUD — lights-only mode with Pattern 1 selected (earlier version preview).</em></p>

The equipment-inspired HUD introduced in v0.15.5 is larger (400×174). The v0.15.7 controller adds VIbrant by Proper branding and indicates the active siren tone or airhorn above the three-position slider. It retains the illuminated OFF / LIGHTS / PURSUIT indicators, live pattern display and audible pattern confirmation. Visibility and auto-hide are configurable. Use **borderless or windowed mode** for HUD compatibility; the panel is a separate click-through overlay.

## 🚔 Supported Police Vehicles

| Vehicle | Custom patterns |
| --- | --- |
| Bravado Buffalo Police | 15 patterns |
| Invetero Coquette Police | 14 patterns (no Amber Sweep) |
| Vapid Stanier Police | 15 patterns, including support for preset 2 |
| Police Montagne | Custom roof flashes on verified equipment, including compatible AI takeovers |
| Vapid Lowline Police | 15 on mapped primary configurations; 6 experimental on alternate 47-row configuration |
| Sheriff Bravado Bison 1800 (Sheriff Department preset 2) | Mapped red/blue flash patterns with synchronized front/rear center lights (v0.15.6) |

The alternate Lowline configuration supports W Split, W Double, W Comet, FS Double 80, FS Triple90 and DVI Ultra. Unsupported selections temporarily fall back to W Split while retaining the preferred pattern. Physical bank mapping and overlapping-group behavior remain experimental.

> [!IMPORTANT]
> Exact lighting configurations are required. v0.15.6 adds mapped Sheriff Bison preset 2 support; the earlier v0.15.5 release supports the original four models only. Incompatible variants and other vehicles retain factory patterns. Naturally spawned or stolen cruisers can qualify when their mapped equipment matches. Eligible personally registered Sheriff Bison vehicles have a detection fallback in v0.15.6; registration handling still needs independent testing. This is not universal support for AI lighting or every vehicle variant.

## Features

- **Custom emergency lighting** — aggressive pursuit strobes, slower warning sequences, Crossfire, Amber Sweep (where equipped), and DVI-inspired patterns.
- **Enhanced environmental lighting** — adjustable intensity, range and spread on roads, buildings and surrounding objects.
- **Pursuit mode and pattern memory** — retain normal game siren controls and session pattern preferences.
- **Custom audio** — four selectable siren recordings, responsive sustained police airhorn, stereo reflections, independent volume settings and ST300 confirmation tone for supported pattern and mode changes.
- **Parked vehicle lighting and optional AI illumination** — supplemental AI lighting is off by default to prioritize FPS.
- **VISE integration** — VISE is required from v0.14.1 onward; v0.13.7 remains available as a standalone option for factory patterns.

Native DVI fade illumination uses an optional estimated synchronization setting, disabled by default. Rear deck synchronization is introduced in v0.14.3. Independent front visor synchronization and synchronization between separate vehicles remain planned.

## 📦 Installation — VISE (new builds)

> [!WARNING]
> **Using Kerosene with VODKA? Keep VISE’s `xinput1_4.dll` beside `vodka.exe`.** If a Kerosene install or update asks to replace that file, skip the replacement. Overwriting VISE’s loader can prevent VIbrant from starting.
>
> If the siren controller disappears and `plugins/VIbrant.log` stops updating after a Kerosene update, close the game, reinstall VISE through the VODKA Launcher, then relaunch. This restored VIbrant on our test setup with Kerosene still working.

Requires Windows x64, game build 1.0.2.1 and [VISE](https://github.com/letilav0/VISE/releases).

1. Close the game completely.
2. Install or enable VISE through the VODKA Launcher if your launcher version offers that option. Alternatively, install VISE from its [official releases](https://github.com/letilav0/VISE/releases) following its instructions.
3. Back up your settings. Remove the standalone Make Way script if installed. If upgrading from standalone VIbrant, remove the old `VIbrant.dll` and its INI from `mods`.
4. Download the latest installable VIbrant ZIP from [GitHub Releases](https://github.com/properrrr/VIbrant/releases). Extract it into your VODKA root so the ASI, INI and `VIbrant-Sirens` audio folder land in `plugins`. Alternatively, copy the contents of the ZIP's `plugins` folder directly into your existing plugins folder.
5. Launch the game normally, enter a supported cruiser and activate the emergency lights. Restart the game completely when updating; do not hot-reload VIbrant.

```text
VODKA/
  plugins/
    VIbrant.asi
    VIbrant.ini
    VIbrant-Sirens/   (custom siren and airhorn WAV files)
    VIbrant.log    (created on launch)
```

> [!NOTE]
> Use the INI included with the new build. The GitHub-generated source-code ZIP is not the installable mod. If the plugin does not initialize, check the VISE log and `plugins/VIbrant.log` (or Windows Temp if the plugin folder is not writable).

Players need only the ASI, INI and audio folder in the plugins folder after VISE is installed. Starting with v0.15.6, the installable ZIP contains the essential runtime files, instructions, credits and licenses; the corresponding source archive is provided separately for developers. Older releases bundle source in `Extras`. No compilation is needed for installation.

For [standalone v0.13.7](https://github.com/properrrr/VIbrant/releases/tag/v0.13.7), VISE is not required. With the game closed, extract the DLL and INI into `mods` and follow that release's original installation instructions. If switching from a VISE-based VIbrant build, remove its ASI and INI from `plugins` first.

## Configuration

Edit `VIbrant.ini` with the game closed. The included release INI documents available settings. The defaults prioritize performance.

| Option | Default |
| --- | --- |
| Environmental intensity | 800% |
| Player illumination radius | 18 m |
| Player emitters | 1 (combined setting) |
| AI illumination radius | 32 m |
| AI tracking range | 80 m |
| Maximum nearby AI vehicles | 4 |
| Supplemental AI lighting | Disabled |
| Estimated native DVI fade illumination | Disabled |
| Pattern confirmation sound | Enabled |
| Siren-mode confirmation sound | Enabled |
| Custom sirens | Enabled |
| Default siren | Wail |
| Siren volume | 21% |
| Airhorn volume | 75% |
| Reverb | 24% |
| Spatial audio | Enabled |
| Make Way | Enabled in pursuit |

Set `SpatialAudio=0` under `[CustomSirens]` to disable positional audio. To disable traffic yielding, set `Enabled=0` under `[MakeWay]`. Restart the game after changes.

HUD visibility and auto-hide can be configured in the release INI. Set `PatternSound=0` or `ModeSound=0` in `[Audio]` to disable the respective tone. Actual lighting calls and performance depend on the selected pattern, settings and game engine.

## Compatibility

- Windows x64, supported game image **1.0.2.1**.
- The VISE integration was tested on two separate **VODKA** installations. RP75 adds Lowline group selection and livery recovery across the mapped configurations; live regression testing continues.
- VISE is required for new VISE-based releases. LarpCity / CNF and other runners are not yet verified with this integration.
- Xbox controller and keyboard.
- Borderless or windowed mode for the HUD.

Avoid competing siren controllers or script hooks unless compatibility is confirmed. Performance varies by hardware, settings and other mods.

## 🚧 What's Next?

- [ ] **Front windshield visor synchronization** — integrate visor lights into the selected custom pattern.
- [x] **Rear deck synchronization** — introduced in v0.14.3; confirmed on Stanier.
- [x] **Custom sirens** — Wail, Sweep and Alt Sweep introduced in v0.15.5; Police Warning and improved sustained police airhorn in v0.15.7.
- [x] **Native burst playback** — enabled selectively in v0.15.7.
- [ ] **Expanded native burst coverage** — preserve reliable flash assignments on the remaining scripted patterns.
- [x] **Illuminated siren HUD** — expanded panel with active audio indicators.
- [x] **Positional siren audio** — vehicle-centered stereo positioning and distance fade in v0.15.8.
- [x] **Make Way integration** — traffic yields during pursuit.
- [ ] **Multi-vehicle synchronization** — coordinate flash patterns across separate emergency vehicles.
- [x] **Sheriff Bison preset 2 support** — front and rear center synchronization verified in v0.15.6.
- [ ] **Expanded vehicle support** — bring custom patterns to additional emergency vehicles.
- [ ] **Additional flash patterns** — expand Whelen and Federal Signal-inspired sequences.
- [ ] **Improved DVI lighting** — refine fade transitions and environmental synchronization.
- [ ] **Continued FPS optimization** — improve realism while minimizing performance impact.

Unchecked items are planned areas of development, not features included in v0.15.9. VIbrant remains a pre-1.0 project. More bug fixes and supported vehicles are actively being worked on.

## Feedback

Share your clips, favorite patterns and feature requests! Report bugs and suggestions through [GitHub Issues](https://github.com/properrrr/VIbrant/issues). Include your VIbrant version, game/launcher build, hardware, other mods, reproduction steps and `plugins/VIbrant.log` plus the VISE log if relevant (remove private information before posting).

If you enjoy VIbrant, consider giving the repository a ⭐.

## Credits & license

Traffic behavior adapted from [Make Way](https://github.com/nilszh/make-way) by nilszh. The MIT license is included in both release archives.

**Proper** — Project creator and maintainer.

Thanks to [keiranross (Lightbar)](https://github.com/keiranross/lightbar), VISE contributors and [paulohenriquekavasouza (ViceNativeELS)](https://github.com/paulohenriquekavasouza/vicenativeels) for upstream research and code.

**Custom siren and airhorn credits:** original recordings are credited to their respective recordists and pack creators: Whelen Cencom Sapphire 2.0 (Wail and Sweep), Raw Tones (Alt Sweep), Whelen 295 Siren 3.0 (Police Warning), and the maintainer-supplied police airhorn recording (original recorder unknown, phase-matched sustained edit). Earlier releases used FS SSP OLT AIRHORN. See `AUDIO-CREDITS.txt` included in the release for provenance.

**Confirmation audio credit:** Original ST300 confirmation tone from [Luxart Vehicle Control](https://github.com/TrevorBarns/luxart-vehicle-control). Upstream credits: Lt. Caine, TrevorBarns and Faction. See the [audio notice](source/AUDIO-NOTICE.txt) for provenance and additional attribution.

VIbrant is licensed under [GPL-3.0](LICENSE.txt). See [UPSTREAM.txt](UPSTREAM.txt), [VISE-LICENSE.txt](VISE-LICENSE.txt) and [VICENATIVEELS-LICENSE.txt](VICENATIVEELS-LICENSE.txt). Corresponding source is included in older release packages in Extras and provided separately starting with v0.15.6; the repository's main-branch source is pending synchronization with the latest updates. Building the embedded audio requires Python 3 and FFmpeg.

Unofficial fan mod; not affiliated with or endorsed by Rockstar Games, Take-Two, Whelen Engineering, Federal Signal or any siren equipment manufacturer. Pattern names and sequences are inspired by real-world equipment, not official manufacturer presets. No game executable included. Selected custom audio recordings are separately credited.

**Light up Vice City your way.**

## PortWatch verification

portwatch-verify-8m9ss7mkicoe
