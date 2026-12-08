// FROZEN COPY of the 0.1.0 engine (commit 1379cf7, engine/include/tesalator/Params.h). Never edit.
// Tesalator engine: every setting the engine reads. Plain values, no plugin code.
//
// The list matches the plugin's full control list, which is fixed from the first build (0.1.0) so that saved projects
// never change. The order of every menu below is part of that list: new entries could only ever be added at the end.

#pragma once

namespace tesalator010
{
    constexpr int kMaxVoices = 8;

    // Sub switch: which octave the Square output plays.
    enum Sub { SubUnison = 0, SubOne = 1, SubTwo = 2 };

    // Waves of the Source oscillator (the built-in oscillator that is only ever used as a source).
    enum SourceWave { SourceSine = 0, SourceTri = 1, SourceSaw = 2, SourceSquare = 3 };

    // The patch list: what can feed the FM, PWM and Fold inputs (one source each).
    enum Patch
    {
        PatOff = 0, PatSource, PatSidechain, PatLfo, PatEnvelope, PatVelocity, PatModWheel, PatAftertouch,
        PatSquare, PatTri, PatSine, PatPwm, PatFold,
        kNumPatch
    };

    // What can feed the soft sync input.
    enum SyncFrom { SyncOff = 0, SyncSource = 1, SyncSidechain = 2 };

    enum FmType { FmLinear = 0, FmExponential = 1 };
    enum LfoWave { LfoSine = 0, LfoTri = 1, LfoRampUp = 2, LfoRampDown = 3, LfoSquare = 4, LfoRandom = 5 };
    enum AmpMode { AmpEnv = 0, AmpDrone = 1 };

    // The five outputs, in mixer order.
    enum Output { OutSquare = 0, OutTri = 1, OutSine = 2, OutPwm = 3, OutFold = 4, kNumOutputs = 5 };

    // The Source oscillator's frequency as a multiple of the note.
    constexpr int kNumRatios = 16;
    constexpr float kRatios[kNumRatios] = { 0.25f, 0.5f, 1.0f, 1.41f, 1.5f, 2.0f, 2.5f, 3.0f, 3.5f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 11.0f, 16.0f };
    constexpr int kRatioOne = 2;      // the entry "1"

    struct Params
    {
        // Oscillator
        float coarse = 0.0f;          // semitones, -48..+48 (Pitch Snap / Scale applied by the engine)
        float fine = 0.0f;            // semitones, -1..+1
        bool lfoMode = false;         // the module's LFO button: 7 octaves down
        int sub = SubUnison;
        // Source oscillator
        int srcRatio = kRatioOne;     // index into kRatios
        float srcFine = 0.0f;         // semitones, -1..+1
        int srcWave = SourceSine;
        bool srcKeys = true;          // follows the notes (off: ratio x MIDI note 48)
        // FM and sync
        int fmFrom = PatSource;
        float fmDepth = 0.0f;         // 0..1
        int fmType = FmLinear;
        int syncFrom = SyncOff;
        // PWM shape
        float pwmWidth = 0.5f;        // 0..1
        float pwmShape = 0.5f;        // 0 = split triangle .. 1 = stepped triangle
        int pwmFrom = PatLfo;
        float pwmAmount = 0.0f;       // -1..+1
        // Wavefolder
        float fold = 0.3f;            // 0..1
        float symmetry = 0.0f;        // -1..+1
        int foldFrom = PatOff;
        // LFO (one, shared by all voices)
        float lfoRate = 1.0f;         // Hz
        int lfoWave = LfoSine;
        // Side chain
        float scGain = 0.0f;          // dB, 0..+24
        // Mixer
        float mix[kNumOutputs] = { 0.7f, 0.0f, 0.0f, 0.0f, 0.5f };
        float volume = 0.6f;          // 0..1
        // Amp
        float envAttack = 0.15f, envDecay = 0.55f, envSustain = 0.7f, envRelease = 0.5f;   // 0..1 each
        float velocity = 0.5f;        // 0..1: how much the velocity changes the loudness
        int ampMode = AmpEnv;
        // Playing
        int voices = 3;               // menu index: 0 = Mono, 1..7 = 2..8 voices
        float glide = 0.0f;           // 0 = off, up to about 2 s
        int snap = 0;                 // 0 Off, 1 Semitones, 2 Steps
        int scale = 0;                // 0 Off, 1..28
        int key = 0;                  // 0 = C .. 11 = B
        int quality = 1;              // 0 = 2x, 1 = 4x, 2 = 8x oversampling
    };

    // True if anything is patched from this source (the panel dims a section nothing is patched from).
    inline bool isPatched (const Params& p, int source)
    {
        if (p.fmFrom == source || p.pwmFrom == source || p.foldFrom == source) return true;
        if (source == PatSource) return p.syncFrom == SyncSource;
        if (source == PatSidechain) return p.syncFrom == SyncSidechain;
        return false;
    }
} // namespace tesalator010
