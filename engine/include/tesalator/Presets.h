// Tesalator engine: the factory presets (the Preset menu). Plain C++, no plugin code. Header only.
//
// Entry 0 is Init (every control at its default). Entries 1..3 remake the three patch examples of the module's manual
// (pages 13 to 18) with what TESALATOR has: there is no filter, the envelope plays the part of the envelope generator
// and VCA, the keys are the keyboard, and the Source oscillator is the "separate oscillator". The rest are my own
// designs. Entries are only ever added at the END of the list: the Preset menu's choice is saved with a project, so the
// order of existing entries must never change.
//
// A preset sets every control that makes the sound (each one it does not mention goes back to its default, except the
// mixer, which starts empty). It never changes Pitch Snap, Scale, Key or Quality: those are the player's own set-up
// and stay as they are. No preset needs the side chain or any other setting in Logic.
//
// Level matched: each preset's Volume is chosen so one note (C4, velocity 100) plays about as loud as Init (the engine
// test checks it at several notes, sample rates and qualities). Struck sounds are matched on the start of the note;
// Fold Pluck is set 1 dB under so that a chord of four stays below full scale.

#pragma once
#include "Params.h"

namespace tesalator
{
namespace presets
{
    constexpr int kNumPresets = 13;      // Init + 3 from the manual + 9 of my own
    constexpr int kNumManual = 3;        // entries 1..3

    inline const char* name (int i)
    {
        static const char* const names[kNumPresets] = {
            "Init",
            "East Coast Voice", "FM Voice", "Folded PWM Voice",
            "Glide Sub Bass", "Wheel Sync Lead", "Split Triangle Pad", "Stepped Organ", "Glass Bell",
            "Fold Pluck", "PWM Brass", "Self-Patch Growl", "Folding Drone" };
        return (i >= 0 && i < kNumPresets) ? names[i] : "";
    }

    // Init: exactly the defaults (Params() is the first-load sound, the same values as the plugin's control defaults).
    inline Params init() { return Params(); }

    inline Params get (int i)
    {
        Params p = init();
        if (i <= 0 || i >= kNumPresets) return p;
        for (float& m : p.mix) m = 0.0f;       // every preset below sets its own levels
        float* mix = p.mix;

        switch (i)
        {
            case 1:   // East Coast Voice (manual, page 13): Square one octave down, PWM and Triangle into the mixer; the
                      // envelope opens the amp. (The module's patch also runs through a filter, which TESALATOR has not.)
                p.sub = SubOne;
                p.pwmShape = 0.30f;
                mix[OutSquare] = 0.60f; mix[OutTri] = 0.75f; mix[OutPwm] = 0.45f;
                p.envAttack = 0.20f; p.envDecay = 0.62f; p.envSustain = 0.60f; p.envRelease = 0.52f;
                p.volume = 0.6283f;
                break;

            case 2:   // FM Voice (manual, page 15): the Sine, its frequency modulated by a separate sine (the Source
                      // oscillator at the same pitch), linear, as the manual says East Coast synths did.
                p.fmDepth = 0.43f;
                mix[OutSine] = 0.90f;
                p.envAttack = 0.15f; p.envDecay = 0.65f; p.envSustain = 0.60f; p.envRelease = 0.55f;
                p.volume = 0.6479f;
                break;

            case 3:   // Folded PWM Voice (manual, page 17): the wavefolder, with the PWM output patched into its Fold
                      // input. The slow movement of the PWM width (from the LFO) is my addition.
                p.foldFrom = PatPwm; p.fold = 0.70f; p.symmetry = 0.15f;
                p.pwmShape = 0.60f;
                p.pwmAmount = 0.45f; p.lfoWave = LfoTri; p.lfoRate = 0.40f;
                mix[OutFold] = 0.85f;
                p.envAttack = 0.15f; p.envDecay = 0.62f; p.envSustain = 0.65f; p.envRelease = 0.55f;
                p.volume = 0.7228f;
                break;

            case 4:   // Glide Sub Bass: a sine and a square, an octave and two octaves down. Mono with glide.
                p.coarse = -12.0f; p.sub = SubOne;
                mix[OutSine] = 0.85f; mix[OutSquare] = 0.45f;
                p.voices = 0; p.glide = 0.65f; p.velocity = 0.60f;
                p.envAttack = 0.05f; p.envDecay = 0.55f; p.envSustain = 0.70f; p.envRelease = 0.40f;
                p.volume = 0.5842f;
                break;

            case 5:   // Wheel Sync Lead: tuned a hair flat of an octave up and pulled into tune by soft sync from the
                      // Source oscillator. The mod wheel raises the pitch against the sync, which tears the tone.
                p.coarse = 12.0f; p.fine = -0.08f; p.sub = SubOne;
                p.syncFrom = SyncSource;
                p.fmFrom = PatModWheel; p.fmType = FmExponential; p.fmDepth = 0.50f;
                mix[OutSquare] = 0.45f; mix[OutTri] = 0.70f;
                p.voices = 0; p.glide = 0.55f;
                p.envAttack = 0.10f; p.envDecay = 0.55f; p.envSustain = 0.80f; p.envRelease = 0.45f;
                p.volume = 0.6782f;
                break;

            case 6:   // Split Triangle Pad: the split-triangle end of the PWM wave, its width swept slowly by the LFO, a
                      // quiet triangle under it; slow attack and release.
                p.pwmShape = 0.0f;
                p.pwmAmount = 0.70f; p.lfoWave = LfoTri; p.lfoRate = 0.35f;
                mix[OutPwm] = 0.65f; mix[OutTri] = 0.50f;
                p.voices = 5; p.velocity = 0.30f;
                p.envAttack = 0.70f; p.envDecay = 0.65f; p.envSustain = 0.85f; p.envRelease = 0.75f;
                p.volume = 0.7055f;
                break;

            case 7:   // Stepped Organ: the stepped-triangle end of the PWM wave over a sine and a square an octave down;
                      // full sustain, no velocity.
                p.pwmShape = 1.0f; p.pwmWidth = 0.75f; p.sub = SubOne;
                mix[OutPwm] = 0.60f; mix[OutSine] = 0.60f; mix[OutSquare] = 0.30f;
                p.voices = 7; p.velocity = 0.0f;
                p.envAttack = 0.15f; p.envDecay = 0.30f; p.envSustain = 1.00f; p.envRelease = 0.35f;
                p.volume = 0.4798f;
                break;

            case 8:   // Glass Bell: the sine, modulated by the Source oscillator at 3.5 times the note (not a whole
                      // number, so it clangs like metal); struck, with a long decay.
                p.srcRatio = 8;                                        // 3.5
                p.fmDepth = 0.44f;
                mix[OutSine] = 0.90f;
                p.voices = 7; p.velocity = 0.70f;
                p.envAttack = 0.0f; p.envDecay = 0.80f; p.envSustain = 0.0f; p.envRelease = 0.75f;
                p.volume = 0.5880f;
                break;

            case 9:   // Fold Pluck: the envelope patched into Fold, so each note starts bright and closes down.
                p.foldFrom = PatEnvelope; p.fold = 0.80f; p.symmetry = 0.10f;
                mix[OutFold] = 0.90f;
                p.voices = 5; p.velocity = 0.70f;
                p.envAttack = 0.0f; p.envDecay = 0.66f; p.envSustain = 0.15f; p.envRelease = 0.55f;
                p.volume = 0.7420f;
                break;

            case 10:  // PWM Brass: the envelope narrows the PWM wave as each note speaks, over the square; velocity.
                p.pwmShape = 0.25f; p.pwmWidth = 0.80f;
                p.pwmFrom = PatEnvelope; p.pwmAmount = -0.80f;
                mix[OutPwm] = 0.65f; mix[OutSquare] = 0.45f;
                p.voices = 5; p.velocity = 0.80f;
                p.envAttack = 0.38f; p.envDecay = 0.60f; p.envSustain = 0.70f; p.envRelease = 0.45f;
                p.volume = 0.8107f;
                break;

            case 11:  // Self-Patch Growl: the voice's own square, two octaves down, patched into Fold: the sine is folded
                      // and unfolded in turn, which puts a growl under the note. Mono with a little glide.
                p.sub = SubTwo;
                p.foldFrom = PatSquare; p.fold = 0.70f; p.symmetry = -0.20f;
                mix[OutFold] = 0.85f;
                p.voices = 0; p.glide = 0.50f;
                p.envAttack = 0.05f; p.envDecay = 0.55f; p.envSustain = 0.75f; p.envRelease = 0.40f;
                p.volume = 0.6093f;
                break;

            case 12:  // Folding Drone: always sounding at the last note (Env / Drone at Drone). The LFO, very slowly,
                      // opens and closes the wavefolder and moves the split triangle; an octave down.
                p.coarse = -12.0f; p.sub = SubOne;
                p.foldFrom = PatLfo; p.fold = 0.80f; p.symmetry = 0.25f;
                p.pwmShape = 0.15f; p.pwmAmount = 0.60f;
                p.lfoWave = LfoTri; p.lfoRate = 0.08f;
                mix[OutFold] = 0.65f; mix[OutPwm] = 0.35f; mix[OutSquare] = 0.25f;
                p.ampMode = AmpDrone;
                p.volume = 0.6435f;
                break;

            default:
                break;
        }
        return p;
    }
} // namespace presets
} // namespace tesalator
