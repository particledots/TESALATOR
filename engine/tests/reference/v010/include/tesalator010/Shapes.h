// FROZEN COPY of the 0.1.0 engine (commit 1379cf7, engine/include/tesalator/Shapes.h). Never edit.
// Tesalator engine: the two shapes of the PWM output, and the wavefolder's amount. Plain maths, header only.
// Used by the oscillator (MainOsc), the self-tests and the panel (to draw the shapes).
//
// Both PWM shapes are read from the triangle x (-1..+1). They are new in Tesalator, worked out from the four little
// wave pictures on page 9 of the module's manual (the knobs at their ends):
//
//   Split triangle    the triangle is cut at +t and -t; the parts beyond the cuts are moved one unit towards the
//                     middle, so the wave jumps there. Width moves the cuts.
//   Stepped triangle  four levels (-1, -1/3, +1/3, +1), changing at -w, 0 and +w (COMPLICATOR's staircase).
//                     Width low: nearly a square with small ledges. Width high: stairs with a narrow top.

#pragma once
#include <algorithm>
#include <cmath>

namespace tesalator010
{
namespace shapes
{
    // Width knob (0..1) to the cut of the split triangle, and to the step point of the stepped triangle.
    inline float splitCut (float width)  { return 0.12f + 0.70f * std::clamp (width, 0.0f, 1.0f); }
    inline float stepPoint (float width) { return 0.15f + 0.63f * std::clamp (width, 0.0f, 1.0f); }

    // The split triangle is scaled so that it always reaches full size somewhere.
    inline float splitScale (float t) { return 1.0f / std::max (t, 1.0f - t); }
    // Which way the split triangle is moved at x: -1 above the upper cut, +1 below the lower one, else 0.
    inline float splitShift (float x, float t) { return x > t ? -1.0f : (x < -t ? 1.0f : 0.0f); }
    // (Upside down against the triangle: as in the manual's pictures, and so that the blend with the staircase does
    // not cancel itself out around the middle of the Width knob.)
    inline float splitOf (float x, float t) { return -splitScale (t) * (x + splitShift (x, t)); }

    inline float steppedOf (float x, float w) { return x > w ? 1.0f : (x > 0.0f ? 1.0f / 3.0f : (x > -w ? -1.0f / 3.0f : -1.0f)); }

    // The PWM output: shape 0 = split .. 1 = stepped.
    inline float pwmOf (float x, float width, float shape)
    {
        const float a = splitOf (x, splitCut (width));
        const float b = steppedOf (x, stepPoint (width));
        return a + shape * (b - a);
    }

    // Wavefolder: the gain in front of the folder. Fold 0 = 1 (a sine passes through unchanged), Fold 1 = 10.
    inline float foldGain (float fold)
    {
        const float f = std::clamp (fold, 0.0f, 1.0f);
        return 1.0f + 9.0f * f * f;
    }
    // Symmetry pushes the sine this far off centre (in front of the folder) at either end of its knob.
    constexpr float kSymmetryRange = 1.0f;
} // namespace shapes
} // namespace tesalator010
