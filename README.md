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

VIbrant gives you control over emergency lighting and sirens in Vice City. Choose a flash pattern, run alternating headlights with the lightbar and toggle the spotlight independently. The controller shows your active lights, pattern and siren tone.

**[Get VIbrant v0.15.11 — Spotlight & Wig-Wags](https://github.com/properrrr/VIbrant/releases/tag/v0.15.11)** · Choose `VIbrant-v0.15.11.zip` under **Assets**.

**Inspired by real-world emergency lighting. Built for Vice City. Controlled by you.**

> [!IMPORTANT]
> **VISE is required for VIbrant v0.14.1 and newer.** It provides the game updates that keep the controller HUD, flash timing and environmental lighting in sync.
>
> The old standalone v0.14.0 remains withdrawn. Do not combine the legacy DLL with the new ASI.

## Choose your version

| Version | VISE required? | Best for |
| --- | --- | --- |
| **[v0.15.11 — Spotlight & Wig-Wags](https://github.com/properrrr/VIbrant/releases/tag/v0.15.11)** | Yes | Spotlights, automatic wig-wags, private lightbars, spatial sirens and pursuit traffic on native and legacy renderers |
| **[v0.13.7 — Standalone](https://github.com/properrrr/VIbrant/releases/tag/v0.13.7)** | **No** | Easy drag-and-drop installation, original in-game flash patterns, enhanced environmental lighting and siren controller |

> [!TIP]
> **Prefer the original in-game patterns? No VISE needed!** [Download VIbrant v0.13.7](https://github.com/properrrr/VIbrant/releases/tag/v0.13.7) and simply extract `VIbrant.dll` and `VIbrant.ini` into your game's `mods` folder. This standalone edition keeps the factory flash patterns while providing VIbrant's lighting enhancements and siren controller. Use the installable release ZIP, not the source-code archive. This is an older release and does not include the new custom patterns or subsequent fixes.

## 🚨 v0.15.11 — Spotlight & Wig-Wags

- Toggle the spotlight independently on equipped Buffalo, Stanier, Lowline, Bison 1800 and Montagne presets.
- Headlights flash automatically with the lightbar and keep flashing when you switch between Lights Only and Pursuit. Choose single, double or rapid wig-wags, or flash both high beams together.
- Compatible vehicles temporarily switch off the low beams during wig-wags and restore them afterward.
- The controller now shows **SPOTLIGHT** and **FLASH** without hiding the pattern name.

**[Upgrading from v0.15.10?](https://github.com/properrrr/VIbrant/releases/tag/v0.15.11)** Close the game and replace only `plugins/VIbrant.asi`. Keep your INI and siren files.

## 🚨 v0.15.10 — Native Renderer Compatibility

- Fixed a startup check that could leave VIbrant inactive with VODKA Continued’s native renderer, even when VISE loaded the plugin. Legacy rendering remains supported.
- Improved startup diagnostics in `VIbrant.log`. Flash patterns, sirens, HUD and controls are unchanged.

## 🚨 v0.15.9 — Private Lightbars & Montagne Support

- Supported cruisers keep custom patterns near AI police when VIbrant can safely separate their lightbars.
- Police Montagne support includes compatible AI cruisers you take over. On supported setups, the push bar and rear deck follow the pattern while the visor keeps its DVI timing.
- Improved preset 2 detection for the Stanier and Sheriff Bison 1800, expanded Lowline support and reduced repeated lighting and traffic checks.

[View older patch notes on GitHub Releases](https://github.com/properrrr/VIbrant/releases)

## 🎮 Controls

### Spotlight and headlight flash

| Input | Action |
| --- | --- |
| **Ctrl + Shift + 4** | Toggle the spotlight independently of the lightbar |
| **Ctrl + Shift + 5** | Toggle headlight flashing. If you switch it off, it stays off until you turn it back on or cycle the lightbar |
| **Ctrl + Shift + B** | Cycle through single, double, rapid and paired styles while FLASH is off |
| **Ctrl + Shift + 0** | Turn off the spotlight and FLASH while leaving the lightbar alone |

**NOT FITTED** means the preset does not report the required spotlight equipment. If you see **TEST FIRST**, park with emergency lights off. Hold **Ctrl + Shift** for each shortcut. Press **T**, then **4**. After **OFF VERIFIED**, press **Y** if the spotlight lit up or **N** if it stayed dark. VIbrant saves the result for that model.

### Lightbar and siren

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
<p align="center"><em>Earlier controller preview with Lights Only and W Double selected.</em></p>

The controller shows the active siren tone or airhorn, the three lightbar stages and your selected pattern. The current version also indicates **SPOTLIGHT** and **FLASH**. Use **borderless or windowed mode** for the HUD. You can adjust visibility and auto-hide in `VIbrant.ini`.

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

- **Spotlight and wig-wags** — control the spotlight manually and set headlight flashing to follow the lightbar, run only in Pursuit or start manually.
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
4. **From v0.15.10**, replace only `plugins/VIbrant.asi` and keep your settings and audio files. **For a fresh install**, download `VIbrant-v0.15.11.zip` from [GitHub Releases](https://github.com/properrrr/VIbrant/releases/tag/v0.15.11) and merge its `plugins` folder into your VODKA installation.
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
> For a fresh install, use the included INI. The GitHub-generated source-code ZIP is not the installable mod. If the plugin does not initialize, check the VISE log and `plugins/VIbrant.log` (or Windows Temp if the plugin folder is not writable).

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

### Headlight flash settings

If you're keeping an older INI, the defaults work without edits. To customize headlight flashing, add or update these entries under `[Auxiliary]`.

| Setting | Default | Effect |
| --- | --- | --- |
| `LightbarFlash` | `1` | Start FLASH with the lightbar. Set to `0` for pursuit-only or manual operation. |
| `PursuitFlash` | `0` | With `LightbarFlash=0`, use `1` for pursuit only or `0` for manual control. |
| `FlashStyle` | `0` | `0` single, `1` double, `2` rapid, `3` paired high beams |
| `AutoLowBeam` | `1` | Temporarily switch off compatible low beams during wig-wags. Use `0` to leave them on. |

### Audio, traffic and HUD

Set `SpatialAudio=0` under `[CustomSirens]` to disable positional audio. To disable traffic yielding, set `Enabled=0` under `[MakeWay]`. Restart the game after changes.

HUD visibility and auto-hide can be configured in the release INI. Set `PatternSound=0` or `ModeSound=0` in `[Audio]` to disable the respective tone. Actual lighting calls and performance depend on the selected pattern, settings and game engine.

## Compatibility

- Windows x64, supported game image **1.0.2.1**.
- VIbrant supports native and legacy rendering in VODKA Continued. The v0.15.11 release build passed 92 offline tests.
- VISE is required for new VISE-based releases. LarpCity / CNF and other runners are not yet verified with this integration.
- Xbox controller and keyboard.
- Borderless or windowed mode for the HUD.

Avoid competing siren controllers or script hooks unless compatibility is confirmed. Performance varies by hardware, settings and other mods.

## 🚧 What's Next?

- Expand custom patterns to more police vehicles and lighting layouts.
- Improve front visor synchronization, DVI fades and native burst coverage.
- Explore synchronized patterns across multiple emergency vehicles.
- Continue optimizing frame rates during busy scenes.

## Feedback

Share your clips, favorite patterns and feature requests! Report bugs and suggestions through [GitHub Issues](https://github.com/properrrr/VIbrant/issues). Include your VIbrant version, game/launcher build, hardware, other mods, reproduction steps and `plugins/VIbrant.log` plus the VISE log if relevant (remove private information before posting).

If you enjoy VIbrant, consider giving the repository a ⭐.

## Credits & license

Thanks to **aguila130** for the ELS VI lighting research that inspired the spotlight and wig-wag tests.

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
