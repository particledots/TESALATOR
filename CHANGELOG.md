# Changelog

## 0.2.0 — milestone 2 (tested in Logic on the Intel Mac 2026-12-08: works)

- Factory presets, and the Preset menu turned on: Init, the manual's East Coast, FM and Folded PWM voices, Glide Sub
  Bass, Wheel Sync Lead, Split Triangle Pad, Stepped Organ, Glass Bell, Fold Pluck, PWM Brass, Self-Patch Growl and
  Folding Drone. Level matched; they never change Pitch Snap, Scale, Key or Quality. The choice is saved with the
  project (a 0.1.0 project reads Custom).
- The control list is unchanged (40 controls), and the sound engine is unchanged: the tests compare it, and a saved
  0.1.0 project, with a frozen copy of the 0.1.0 engine (`engine/tests/reference/v010`).
- The panel: the "M2" mark is gone and the Preset menu is a little wider.
- Fixed: the plugin's hidden description text was cut off at a ";".
- `check/golden/state-0.2.0.xml` is restored by every later version's check.
- Tested in Logic on the Intel Mac: everything in the test list works; no crackles, pops, artifacts or silent
  presets. Details in the README's Test results.

## 0.1.0 — milestone 1 (tested in Logic on both Macs 2026-12-08: works)

- One triangle-core oscillator per voice: Square / Sub (unison, one or two octaves down), Triangle, Sine, the PWM wave
  (split triangle morphing into a stepped triangle, with Width, Shape and Mod Amt) and the wavefolder (Fold, Symmetry).
- Coarse, Fine, LFO mode, FM (linear or exponential), soft sync.
- Patch bay: To FM, To Sync, To PWM, To Fold, fed by a built-in Source oscillator, Logic's side chain, one LFO, the
  envelope, velocity, mod wheel, aftertouch or the voice's own outputs.
- Mixer for the five outputs, Volume, ADSR envelope, Velocity, Env / Drone, Voices (Mono or 2-8), Glide.
- Pitch Snap, Scale (28) and Key; Quality 2x / 4x / 8x heavy (4x on first load).
- The panel in the gold sections look, 680 x 744 units, Zoom 75-200% (saved with the project), live scopes and lamps.
  The Preset menu is marked M2.
- The complete control list (40 controls) is fixed from this version: `check/golden/layout-0.1.0.txt`. A project saved
  by 0.1.0 is stored in `check/golden/state-0.1.0.xml` and restored by every later version's check.
- Engine self-test, plugin-layer check (`TesalatorCheck`), auval and pluginval (both can fail the build).
- Tested in Logic on the M4 Mac mini and the Intel Mac: everything in the test list works; no notable audio artifacts
  or crackling. Details in the README's Test results.
