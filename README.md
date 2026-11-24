# HB500 — 500-series style preamp by Humble Bexar Audio (AU / VST3 / AUv3 for macOS, Windows and iOS)

An original preamp plug-in built as one module of a channel strip: a tall, narrow 500-series style faceplate in **polished black enamel** (with polished cream enamel and six brushed-metal finishes to choose from), with a **GAIN** control that drives a discrete gain stage and output transformer, a **TONE** tilt control, an **OUTPUT** trim, and an analog **VU meter on the input** with real VU ballistics.

![HB500, Polished Enamel Black finish](docs/images/enamel-black.png)

## How it works
- **Gain stage:** GAIN (−12 to +30 dB) feeds a model of a discrete op-amp stage with soft rails at +2 dBFS (about 20 dB above 0 VU at the −18 dBFS reference, like a ±16 V hardware preamp). It's clean at nominal level (about 0.1 % THD, mostly 2nd harmonic), then thickens, saturates and finally clips as you push it.
- **Output transformer:** the low band (below ~140 Hz) saturates first, so bass and kick get thicker before the mids break up. A gentle 1-pole roll-off at 70 kHz keeps the top end smooth.
- **Tone:** a tilt EQ pivoting at 800 Hz: low shelf down and high shelf up by the same amount (Bright), or the reverse (Dark), up to ±5 dB at the extremes.
- **Oversampling:** the nonlinear stages run at 4× (JUCE polyphase IIR), so driving it hard doesn't alias. The small latency is reported to the DAW.
- **Input VU:** full-wave average scaled to read sine RMS, through 2nd-order needle mechanics: 99 % in 300 ms, 1.25 % overshoot. It reads the signal *arriving at the plug-in*, before GAIN, for gain staging.

## Controls
| Control | Range | What it does |
|---|---|---|
| **GAIN** | −12 to +30 dB | Drive into the gain stage and transformer. 0 dB is unity. |
| **TONE** | Dark 5 – Bright 5 dB | Tilt EQ around 800 Hz. Centre is Flat. |
| **OUTPUT** | −24 to +12 dB | Level out of the module. Turn it down as you push GAIN. |
| **Ø** | on/off | Polarity flip (amber LED). |
| **IN** | on/off | Module in (green LED) or out. Out is a bit-exact pass-through at the same latency, with a click-free 15 ms crossfade. Host bypass uses the same path. |
| **VU meter** | −20 to +3 VU | Input level. **Click it** to change the reference: 0 VU = −20, −18 (default) or −14 dBFS. The current one is printed on the meter face. |
| **PEAK** | LED | Lights when the gain stage is within 3 dB of its rails; 250 ms hold. |
| **FINISH** | 8 small round swatches, bottom left | Faceplate finish (see below). |
| **?** | button | Opens the built-in instructions. |

## The panel
The window is the HB500 module seated in a 500-series rack slot, with the edges of the neighbouring modules and the rack rails visible, so it reads as one part of a channel strip. Everything is drawn live in code:
- a polished enamel plate (black or cream) with two soft-box reflections, a top sheen and fine orange-peel texture, or a brushed-metal plate for the six metal finishes
- **HUMBLE BEXAR AUDIO** printed at the top, the **HB500** nameplate and a red rule
- a back-lit cream VU meter in a black bezel with a chrome lip, black and red scale, percentage scale, pivot hood, needle shadow and glass glare
- black knurled knob skirts with a cream pointer line, under machined aluminium caps with an engraved indicator groove
- printed knob scales, amber readouts in recessed windows (click to type a value)
- metal push buttons with built-in LEDs, a red PEAK LED
- four Phillips screws

### Faceplate finishes
Choose a finish with the eight small round **FINISH** swatches at the **bottom left of the faceplate**: the selected swatch has an amber ring and its short name is shown beside the swatches. Right-clicking the faceplate or clicking the HB500 nameplate gives the same choices. "Humble Bexar Audio" is on every finish. The six metal finishes are brushed; the two enamel finishes are polished gloss, not brushed:

| Finish | Look | Lettering | Knob caps |
|---|---|---|---|
| **Silver** | Brushed aluminium | Black | Aluminium |
| **Gunmetal Blue** | Dark blued steel, brushed | White | Blued steel |
| **Burnt Orange** | Brushed burnt-orange metal | White | Bronze |
| **Vintage** | Aged champagne brass, brushed, darker worn edges, light patina | Dark brown | Brass |
| **Glacier Blue** | Pale icy-blue brushed metal | Navy | Aluminium |
| **Pecan** | Warm pecan-brown brushed metal | Cream | Bronze |
| **Polished Enamel Cream** | Glossy cream enamel | Black | Aluminium |
| **Polished Enamel Black** (default) | Deep gloss black enamel | Cream | Aluminium |

| Silver | Gunmetal Blue | Burnt Orange | Vintage |
|---|---|---|---|
| ![](docs/images/silver.png) | ![](docs/images/gunmetal-blue.png) | ![](docs/images/burnt-orange.png) | ![](docs/images/vintage.png) |
| **Glacier Blue** | **Pecan** | **Enamel Cream** | **Enamel Black** |
| ![](docs/images/glacier-blue.png) | ![](docs/images/pecan.png) | ![](docs/images/enamel-cream.png) | ![](docs/images/enamel-black.png) |

The finish only changes the look. It's saved with your session, and the last finish you pick becomes the default for new instances. That default is stored in `~/Library/Application Support/Humble Bexar Audio/HB500.settings` (on Windows, `%APPDATA%\Humble Bexar Audio\HB500.settings`).

- **Knobs:** drag up or down. Double-click resets to the default. Click the number to type a value.
- **Resizing:** drag the corner. The panel scales from 50 % to 150 % of 300 × 840 (it opens at 90 %) and keeps its proportions.
- **Changing the look:** colours of each finish are in `ui::palette()` in `PluginEditor.cpp`; the enamel and brushed textures are in `ui::makePlate()`; positions are in namespace `geo`.
- **Fonts:** Fira Sans (SIL Open Font License) is embedded from `Resources/fonts`, so the panel looks the same on every system.

## User guide
`docs/HB500 User Guide.pdf` (Frazzler template) covers installing on macOS, Windows and iOS, a quick start, every control, the VU meter and reference levels, the finishes, starting settings, troubleshooting, uninstalling and specifications. Both installers include it:
- **macOS:** `/Applications/Humble Bexar Audio/HB500 User Guide.pdf`
- **Windows:** `C:\Program Files\Humble Bexar Audio\HB500\`, plus a Start menu shortcut

To change it, edit `docs/make_user_guide.py` and run `python3 docs/make_user_guide.py` (needs `pip install reportlab`). If you put the Humble Bexar circle badge at `Resources/badge.png`, it's placed on the cover automatically.

The screenshots in `docs/images` are rendered from the real faceplate code by `tools/render_faceplate.cpp`:
```bash
cmake -B build-render -DHB500_RENDER_TOOL=ON
cmake --build build-render --target HB500Render
./build-render/HB500Render_artefacts/Release/HB500Render docs/images 2
```

## Build (macOS)
Requirements: Xcode (with its command-line tools), CMake 3.22 or newer (`brew install cmake`), and internet access the first time, because JUCE 8 is downloaded automatically.

```bash
cd HB500
cmake -B build -G Xcode
cmake --build build --config Release
```

The build copies the plug-in here automatically:
- `~/Library/Audio/Plug-Ins/Components/HB500.component` (AU, used by Logic)
- `~/Library/Audio/Plug-Ins/VST3/HB500.vst3` (Ableton, Cubase, Reaper, Studio One, FL Studio, Bitwig…)
- The standalone app is in `build/HB500_artefacts/Release/Standalone/`

The binary is universal (Apple Silicon and Intel) and runs on **macOS 10.13 High Sierra or later** (Intel Macs from 2017-era systems onward, and every Apple Silicon Mac).

**Windows:** the same CMake project builds a VST3 and a standalone app with Visual Studio 2022 (`cmake -B build` then `cmake --build build --config Release`). AU is skipped automatically. To pick formats yourself, pass `-DHB500_FORMATS="VST3;Standalone"`.

### Validate and load in Logic
```bash
auval -v aufx Msnp Hmbx
```
1. Restart Logic. If it doesn't show up, go to **Logic Pro → Settings → Plug-in Manager**, select it and click **Reset & Rescan Selection**.
2. On any channel strip, open **Audio FX → Audio Units → Humble Bexar Audio → HB500**.

## Building for iPhone and iPad (AUv3)
Requirements: a Mac with Xcode, and an Apple account signed in to Xcode (**Xcode › Settings › Accounts**). A free account works for your own devices; TestFlight and the App Store need a paid Apple Developer Program membership.

```bash
cd HB500
cmake -B build-ios -G Xcode -DCMAKE_SYSTEM_NAME=iOS
open build-ios/HB500.xcodeproj
```

1. In Xcode, select the **HB500_Standalone** target, then under **Signing & Capabilities** choose your team. Do the same for **HB500_AUv3**. If Xcode says the bundle ID is taken, change `BUNDLE_ID` in `CMakeLists.txt` and run the cmake command again.
2. Plug in your iPhone or iPad, pick it as the run destination, choose the **HB500_Standalone** scheme and press **Run**.
3. Open HB500 once on the device. Then add it as an effect in GarageBand, Logic Pro for iPad, AUM, Cubasis or any AUv3 host (**Audio Units › Humble Bexar Audio › HB500**).

Or from the command line: `TEAM_ID=ABCDE12345 ./installer/ios/build_ios.sh` makes a development `.ipa`. Add `METHOD=app-store` for TestFlight or the App Store. Apps installed with a free account expire after 7 days; iOS has no installer files, so apps reach other people only through TestFlight or the App Store.

## Starting points
- **Vocal, clean:** GAIN +3 to +6, TONE Bright 1–2, OUTPUT −3 to −6.
- **Vocal with attitude:** GAIN +12 to +15, TONE Bright 1, OUTPUT −12; PEAK flickering on loud words.
- **Kick and snare:** GAIN +10 to +14, TONE Flat, OUTPUT −10. Ø on the snare bottom mic.
- **Bass DI:** GAIN +8 to +12, TONE Dark 1–2, OUTPUT −8 to −10.
- **Drum bus (parallel, on a send):** GAIN +20 to +24, TONE Bright 1, OUTPUT −18.
- **Console-style on every channel:** GAIN +2 to +4, TONE Flat, OUTPUT matched.

## Tests
The DSP core (`Source/HB500DSP.h`) is plain C++ and has 37 tests: unity gain, flat response (±0.22 dB, 20 Hz–20 kHz), GAIN/OUTPUT accuracy, THD at nominal (0.1 %) and driven (8.7 % at +18), 2nd/3rd harmonic presence, the transformer's extra low-frequency distortion, rails holding at maximum drive, the tilt amounts at 50 Hz/800 Hz/10 kHz, polarity, bit-exact bypass, click-free switching, the PEAK LED, VU calibration, rise time and overshoot at 44.1/48/96 kHz, and stability at extreme settings from 88.2 to 768 kHz.

```bash
cmake -B build-tests -DHB500_TESTS_ONLY=ON
cmake --build build-tests
./build-tests/hb500_tests
```

## Making an installer to share
After a Release build, run `./installer/macos/make_installer.sh`. It creates `dist/HB500-1.0.0-macOS.pkg`, which installs the AU and VST3 for all users plus the user guide in `/Applications/Humble Bexar Audio`. **Customize** lets people pick which of the three to install. The installer refuses macOS older than 10.13.

- **Unsigned** (free): works, but macOS blocks it the first time. The other person has to Control-click it and choose Open, or go to **System Settings → Privacy & Security** (**System Preferences → Security & Privacy** on macOS 12 and earlier) and click **Open Anyway**.
- **Signed and notarized** (paid Apple Developer account): no warnings. Create "Developer ID Application" and "Developer ID Installer" certificates, run `xcrun notarytool store-credentials hb500-notary` once, then set `APP_CERT`, `INST_CERT` and `NOTARY_PROFILE` (see the top of the script).

**Windows:** after a Release build, run `iscc installer\windows\HB500.iss` ([Inno Setup 6](https://jrsoftware.org/isinfo.php)). It creates `dist\HB500-1.0.0-Windows-Setup.exe`, which installs the VST3 into `Common Files\VST3`, the standalone app, the user guide and Start menu shortcuts, and adds an uninstaller.

## Building installers on GitHub (no Mac or PC needed)
Push this folder to a GitHub repository. The workflow in `.github/workflows/build.yml` runs on every push. It runs the DSP tests, builds the user guide, then builds:
- **HB500-1.0.0-macOS.pkg** (AU + VST3, universal, checked with auval), on GitHub's Mac machines
- **HB500-1.0.0-Windows-Setup.exe** (VST3 + standalone, Inno Setup)
- the iOS AUv3 and app, unsigned, to check that it compiles

Download them from the run's **Artifacts** section on the **Actions** tab, or run it by hand from **Actions → Build installers → Run workflow**. The Mac installer is unsigned unless you add your Developer ID certificates and notarization login as repository secrets (names at the top of the workflow). The Windows installer is unsigned, so SmartScreen will warn the first time: **More info → Run anyway**.

## Customizing
The company is **Humble Bexar Audio** (manufacturer code `Hmbx`) and the plug-in code is `Msnp`; both are set in `CMakeLists.txt`. Keep them the same in every future version, or hosts treat it as a different plug-in and old sessions lose their settings.

Sound tuning lives at the top of `Source/HB500DSP.h`:
- `kCeilingDbfs`, `kRailKnee`, `kEvenAmount`: where the gain stage clips, how hard, and how much 2nd harmonic it adds
- `kXfmrSplitHz`, `kXfmrDrive`, `kXfmrKnee`: the output transformer's low-band saturation
- `kHfCornerHz`: top-end roll-off
- `kTonePivotHz`, `kToneSlope`: the tilt
- `kPeakDb`, `kPeakHoldMs`: the PEAK LED
- `kVuDamping`, `kVuNaturalHz`: needle ballistics

## Source layout
| File | Purpose |
|---|---|
| `Source/HB500DSP.h` | Gain stage, transformer, tilt EQ, smoothing, bypass, PEAK detector, VU ballistics (no JUCE dependency) |
| `Source/PluginProcessor.*` | Parameters, 4× oversampling, latency, input VU, host bypass, state and finish default |
| `Source/PluginEditor.*` | The module: rack slot, enamel/brushed plate, VU, knobs, readouts, LED buttons, screws, finish swatches, instructions |
| `Resources/fonts/` | Fira Sans (SIL OFL) and its licence |
| `tools/render_faceplate.cpp` | Renders the faceplate screenshots from the real editor |
| `docs/make_user_guide.py` | Builds `docs/HB500 User Guide.pdf` |
| `installer/macos`, `installer/windows`, `installer/ios` | Installers and iOS export |
| `tests/core_test.cpp` | DSP tests |

## A note on naming
"API" and its 500-series module names (such as the 512c) are trademarks of their owner. HB500 is an independent design inspired by that style of preamp module. It doesn't use their name, model numbers, faceplate artwork or code, and it isn't affiliated with them. Keep it that way if you release it publicly.
