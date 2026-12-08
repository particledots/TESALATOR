// FROZEN COPY of the 0.1.0 engine (commit 1379cf7, engine/include/tesalator/MainOsc.h). Never edit.
// Tesalator engine: the main oscillator, a "triangle core". Original code.
//
// A value runs up to +1, turns round, runs down to -1, turns round, as in the module. From it:
//   triangle  the value itself
//   square    the direction of travel (and, from the Sub switch, one or two octaves below it)
//   sine      the triangle bent into a sine shape
//   PWM       the split triangle crossfaded with the stepped triangle (see Shapes.h)
// Soft sync makes it turn round early (only while it is moving away from the middle, so it locks rather than
// scrambles) and pulls it part of the way to the peak it was heading for.
//
// The core, the square, sine, soft sync and staircase are COMPLICATOR's Osc B; the split triangle and the crossfade
// are new. It runs at the oversampled rate and every jump and corner is smoothed (see Blep.h).

#pragma once
#include "Blep.h"

namespace tesalator010
{
    struct MainOut { float tri = 0, square = 0, sine = 0, pwm = 0; };

    // Bits of the 'use' mask: the outputs worth computing (triangle and square cost almost nothing).
    enum { UseMainSine = 1, UseMainPwm = 2 };

    class MainOsc
    {
    public:
        void reset();

        // speed: change of the triangle per (oversampled) sample = 4 x frequency / sample rate.
        // cut, step: the PWM shapes' points (shapes::splitCut / stepPoint of the width); shape: 0 split .. 1 stepped.
        // subMode: 0 = square at the oscillator's pitch, 1 = one octave down, 2 = two octaves down.
        // reverseAt: < 0 for no soft sync in this sample, otherwise how long ago the sync pulse arrived (0..1).
        // An output left out by 'use' comes out as 0.
        void process (double speed, float cut, float step, float shape, int subMode, float reverseAt, int use, MainOut& out);

        float value() const { return (float) x; }

    private:
        // The PWM shapes' points for the sample being computed.
        struct Pwm { float cut = 0.5f, step = 0.5f, shape = 0.5f, scale = 2.0f; bool on = false; };

        void move (double speed, float t0, float t1, int subMode, const Pwm& p);
        void linearPiece (double xa, double xb, float ta, float tb, const Pwm& p);
        void turnRound (double speed, float d, int subMode, const Pwm& p, double xPrev);

        double x = 0.0;
        int dir = 1;              // +1 rising, -1 falling; this is also the square wave
        int sub1 = 1, sub2 = 1;
        BlepOut bSine, bTri, bSquare, bPwm;
        // The PWM width can move a cut or a step past the triangle without the triangle crossing it. These catch such
        // jumps: the two shapes as the last sample saw them, and the sum of the jumps already smoothed this sample.
        float lastShift = 0.0f, shiftIssued = 0.0f;
        float lastLevel = -1.0f / 3.0f, levelIssued = 0.0f;
        int lastUse = 0;
    };
} // namespace tesalator010
