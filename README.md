# TESALATOR

An original AU instrument (also built as VST3) for Logic Pro: one analog-style triangle-core oscillator with square /
sub, triangle, sine, a morphing PWM wave and a wavefolder, with FM, soft sync and a patch bay. Inspired by the
Instruō tš-L (Version 2). It is not a copy, contains no Instruō code or artwork, and is not affiliated with Instruō.
The module's manual was used only to understand what the controls do.

Status: **finished (version 0.2.0).** Both milestones are tested in Logic and work.

## The panel

The panel is in the "gold sections" look of Anamnesis 0.3.1: black, gold hairline frames grouping the controls, cream
knob caps inside gold range arcs, and blue lamps as the only colour (they mean "on" or "chosen"). From the top:

- **Preset / Quality**. The factory presets (below) and the Quality menu.
- **Side chain** (Gain and a lamp that lights while sound arrives), **Source osc** and **LFO**: the three outside
  sources. Their lines run down into the patch bay.
- **Patch**: four rows (**To FM, To Sync, To PWM, To Fold**) and a column for every source. Click a lamp to patch that
  source; click the lit lamp to unplug. Each row takes one source at a time. Sync takes only the Source oscillator or
  the side chain.
- **Oscillator**: Coarse, Fine, the LFO button, FM depth, Lin / Exp, Pitch Snap, Scale and Key.
- **Square, Tri, Sine, PWM shape, Wavefolder**: the module's five outputs, each with a live scope.
- **Mixer**: a level for each of the five, and a scope of the mix.
- **Voices** (and Glide) and **Envelope / Amp** (with Velocity, Env / Drone, output lamps and Volume).

The panel is 680 x 744 units and opens at 100%. The **Zoom** menu (top right) offers 75% to 200% and is saved with the
project. The fixed artwork is drawn once into a stored picture; 30 times a second only the scopes, the lamps and any
value that has changed are redrawn, and nothing is drawn while the window is closed.

A control that does nothing at the moment is dimmed but still works (so it can be set up in advance): the side chain
Gain, the Source oscillator or the LFO when nothing is patched from it; FM depth and Lin / Exp with nothing patched to
FM; Mod Amt with nothing patched to PWM; the envelope, Velocity and Voices in Drone.

## What it does

**The oscillator.** One triangle core per voice; every other wave is made from that triangle, so they stay locked to it.

- **Coarse** (±48 semitones) and **Fine** (±1 semitone). The notes played are the module's 1V/Oct input. Pitch bend ±2.
- **LFO button**: 7 octaves down, never faster than 220 Hz (the manual's ceiling). The oscillator then clicks and
  purrs instead of singing, and is useful as slow movement through the patch bay. The value under Coarse shows Hz.
- **Square** with the **Sub** switch: unison, one octave down, two down.
- **Triangle** and **Sine**.
- **PWM shape**: **Width**, **Shape** (a split triangle morphing into a stepped triangle) and **Mod Amt** (±) for
  whatever is patched to PWM.
- **Wavefolder**: **Fold** and **Symmetry**, folding the sine. With something patched to Fold, the Fold knob sets how
  much of it gets through (only the positive half counts, as on the module; the LFO is moved up into that half).

**Sources for the patch bay.**

- **Source oscillator**: a small second oscillator that is never heard by itself. **Ratio** (0.25 to 16 times the
  note), **Fine**, four waves, and **Keys** (off: it stays at MIDI note 48 times the ratio).
- **Side chain**: Logic's Side Chain menu (top of the plugin window), with **Gain** up to +24 dB.
- **LFO**: one for all voices, 0.02 to 30 Hz, six shapes.
- Each voice's **envelope** and **velocity**, the **mod wheel**, **aftertouch**, and the voice's **own five outputs**
  (as in the manual's self-patches).

**FM and sync.** **FM depth** with **Lin** (the frequency stops at 0 Hz) or **Exp** (up to ±5 octaves). **Soft sync**:
the triangle changes direction when the source starts a new cycle.

**Added because a plugin needs them.** The mixer, **Voices** (Mono or 2 to 8; 4 on first load), **Glide**, an ADSR
**envelope**, **Velocity**, **Env / Drone** (Drone: always sounding at the last note, one voice, like the module),
**Volume**, **Pitch Snap** (Off / Semitones / Steps), **Scale** (Off + 28) and **Key** (all Off on first load), and
**Quality**.

**First load**: Square 70% and Fold 50%, FM patched from the Source oscillator (depth at 0), PWM patched from the LFO
(amount at 0). One note at velocity 100 plays at about -22 dB RMS. All five levels full on eight notes goes well over
full scale (turn Volume down for that).

## Presets

Choose them from the Preset menu on the panel.

| Preset | What it is |
|---|---|
| Init | Every control at its default |
| East Coast Voice | Manual, page 13: Square one octave down, PWM and Triangle |
| FM Voice | Manual, page 15: the Sine, with a second sine (the Source oscillator) on FM, linear |
| Folded PWM Voice | Manual, page 17: PWM patched into Fold; I added slow movement of the PWM width |
| Glide Sub Bass | Sine and square, low, Mono with glide |
| Wheel Sync Lead | Soft-synced octave lead; the **mod wheel** tears the tone |
| Split Triangle Pad | The split triangle, slowly swept, soft attack |
| Stepped Organ | The stepped triangle with sine and square, full sustain |
| Glass Bell | Inharmonic FM, struck |
| Fold Pluck | The envelope patched into Fold |
| PWM Brass | The envelope moving the PWM width |
| Self-Patch Growl | The voice's own low square patched into Fold, Mono |
| Folding Drone | **Drone**: sounds at once and keeps sounding; very slow folding |

A preset sets every control that makes the sound. It **never changes Pitch Snap, Scale, Key or Quality**, and none of
them needs the side chain. They are level matched: one note (C4, velocity 100) is within 1.5 dB of Init (Fold Pluck is
set 1 dB under, so a chord of four stays below full scale). The manual's three patches also run through a filter,
which TESALATOR does not have. The chosen preset is saved with the project; a project saved by 0.1.0 reads **Custom**.

### How the module maps to the plugin

| tš-L | TESALATOR |
|---|---|
| Coarse, Fine, LFO button, Sub switch | the same |
| 1V/Oct input | the notes played |
| Square, Triangle, Sine, PWM, Wavefold outputs | the five mixer levels |
| FM input, FM attenuator, Lin/Exp switch | To FM row, FM depth, Lin / Exp |
| Soft sync input | To Sync row |
| PWM crossfade, PWM CV input and attenuverter | Shape, To PWM row and Mod Amt |
| (width is set only through the CV input) | **Width** knob |
| Wavefold depth / CV input, Symmetry | Fold, To Fold row, Symmetry |

Decisions where the manual says nothing: the two PWM shapes were worked out from the four little wave pictures on
page 9; soft sync reverses the triangle's direction; the FM and Mod ranges; the wavefolder's amount of folding.

## CPU and the Quality menu

**Quality** (2x / **4x** on first load / 8x heavy): everything runs at that multiple of the project's sample rate, with
band-limited waveforms, and is brought back down with one steep filter for all voices together. Changing it while
playing fades out and in.

The engine test measures the heaviest set-up on the GitHub machine (48 kHz, % of one core) and **fails the build** if
4 voices at 4x go over 10%, 8 voices at 4x over 18%, or 8 voices at 8x over 38%. A voice whose release has finished
costs nothing. The measured numbers are written on each Actions run (ENGINE-CPU).

## How it is built and checked

Every push runs the **Build TESALATOR** workflow (GitHub Actions). Nothing is compiled on a Mac at home.

1. **Engine self-test** (Linux): pitch; every wave, the Sub octaves and the PWM shapes; every patch source into every
   input; FM, soft sync, wavefolder; aliasing per wave and per Quality; voices, stealing, Mono, Drone, Glide; the
   first-load sound; switching patch lamps and Quality while playing does not click; heavy random automation; CPU limits;
   **old sounds unchanged** (90 random performances give identical output on this engine and on the frozen 0.1.0 copy);
   the presets (levels, peaks, tuning, never touching Pitch Snap, Scale, Key or Quality).
2. **Plugin-layer check** (`TesalatorCheck`, Linux, no host): the control list against `check/golden/layout-0.1.0.txt`;
   saved projects (from 0.1.0 and 0.2.0); a 0.1.0 project plays sample for sample as on the frozen 0.1.0 engine; the
   presets and the Preset menu; Quality; MIDI timing, bend, wheel, aftertouch and the side chain; the panel at every zoom (the title
   between its ornaments, measured in the drawn pixels), every text fits and touches nothing, no controls overlap, the
   dimming, the patch lamps and menus; the stored artwork is used and the live update costs much less than drawing the
   whole panel; heavy automation. The run uploads **panel-pictures** (also the PWM shapes at the four ends).
3. **macOS build**: AU and VST3, universal (Apple Silicon and Intel), ad-hoc signed, Apple's **auval** and
   **pluginval** (strictness 5, AU and VST3). Either one failing makes the build red. Then the package with the shared
   installer (checked byte-identical) and INSTALL.txt.

## Reused code (all from particledots repos)

- From **Triune**: the repo layout, the workflow, the check program's structure, the panel's drawing method (stored
  artwork, live parts), knobs, switches, lamps and menus, the voice handling, the Source oscillator's core, the
  down-filter and its click-free Quality switch, the installer (unchanged).
- From **COMPLICATOR**: the triangle core with soft sync and the staircase wave (the base of this oscillator), the
  triangle wavefolder and its anti-aliasing, Pitch Snap / Scale / Key, the ADSR, the side chain handling.
- From **Anamnesis 0.3.1** (through Triune): `Style.h` (colours, fonts, lamp), unchanged except names and panel size.
- **New**: the split triangle and its morph into the staircase, the patch bay, the LFO, the side chain as a source and
  as a sync source, the panel layout and its scopes.

## Folders

| Folder | What it is |
|---|---|
| `engine/` | The audio engine and the presets. Plain C++, no plugin code. Reusable for later plugins. |
| `engine/tests/reference/v010/` | The frozen copy of the 0.1.0 engine, only for the tests. Never edited. |
| `plugin/` | The plugin wrapper: what Logic sees, the list of controls (`Parameters`), and the panel. |
| `check/` | `TesalatorCheck`: tests the plugin layer without a host, and its stored references (`golden/`). |
| `tools/install/` | The same installer as the other particledots plugins (unchanged). |
| `.github/workflows/` | The automatic build. |

## Getting the plugin

1. Open the **Actions** tab of this repo and click the latest **Build TESALATOR** run.
2. At the bottom, under **Artifacts**, download **TESALATOR-macOS** and unzip it (twice: the download is a zip
   containing `TESALATOR-macOS.zip`).
3. In Terminal, once, clear the download block: `xattr -dr com.apple.quarantine ~/Downloads/TESALATOR-macOS/*`
4. Double-click `Install-Unofficial-Plugin.command`. It asks for your Mac password once and installs the AU.
5. Restart Logic. It is an instrument: **AU Instruments > particledots > TESALATOR**.

## Notes

- Universal binary (Apple Silicon and Intel), macOS 11 or newer, signed ad-hoc. Test machines: M4 Mac mini (macOS
  Tahoe, Logic Pro 11.2.2) and an Intel Mac (macOS 12.7.8, Logic Pro 10.7.8).
- Fixed identifiers (never to be changed): name TESALATOR, bundle id `com.particledots.tesalator`, manufacturer code
  `Pdot`, plugin code `Tesl`, AU type instrument (`aumu`). Internal name `Tesalator`.
- The 40 controls are fixed from 0.1.0; new ones could only be added at the end.
- Double-click a knob to return it to its default; hold Shift while dragging for finer moves.

## Plan

1. **Milestone 1 (0.1.0)**: everything above, with the complete control list. Tested on both Macs.
2. **Milestone 2 (0.2.0, the last one)**: factory presets (Init, the manual's East Coast, FM and Folded PWM voices, and 9 of my own,
   level matched, never touching Pitch Snap, Scale, Key or Quality) and polish. No change to the control list. Tested
   on the Intel Mac.

## Later (ideas, not built unless asked)

- A filter.
- A second envelope.
- Through-zero FM.
- Drift (slow random pitch wander).
- LFO tempo sync.
- Separate outputs for each of the five waves.

## Test results

**0.2.0, 2026-12-08: works.** Tested in Logic on the Intel Mac, build of commit c314221 (Actions run 48181207852).
Reported:

1. Install.
2. A project saved with 0.1.0: sounds the same, and the Preset menu reads Custom.
3. The presets: work. No crackles, pops or artifacts, and no silence.
4. Choosing presets: Pitch Snap, Scale, Key and Quality did not change.
5. A knob moved after choosing a preset is still there after save and reopen.

**0.1.0, 2026-12-08: works.** Tested in Logic on both Macs (M4 Mac mini and the Intel Mac), build of commit 1379cf7
(Actions run 48170148592). Reported working:

1. Install.
2. Opening the plugin and playing.
3. FM and soft sync.
4. PWM shape and wavefolder.
5. Side chain.
6. Switching Quality with a chord held: no notable audio artifacts or crackling.
7. Resizing; save and reopen.
