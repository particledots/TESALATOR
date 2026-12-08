// FROZEN COPY of the 0.1.0 engine (commit 1379cf7, engine/src/MainOsc.cpp). Never edit.
#include "tesalator010/MainOsc.h"
#include "tesalator010/Shapes.h"

#include <cmath>

// The triangle core, square, sub squares, sine, staircase and soft sync are copied from COMPLICATOR
// engine/src/Oscillators.cpp (Osc B). New in Tesalator: the split triangle, its crossfade with the staircase, and
// skipping the outputs nobody listens to.

namespace tesalator010
{
namespace
{
    constexpr double kHalfPi = 1.570796326794896619231;
    constexpr double kSoftSyncPull = 0.5;    // how far a soft-sync pulse pulls the triangle towards its coming peak

    inline float clampD (float d) { return d < 0.0f ? 0.0f : (d >= 1.0f ? 0.99999f : d); }
    // sin (pi/2 x) for x in -1..+1, as a polynomial (right to a few millionths, and much cheaper than std::sin).
    inline float sineOf (double x)
    {
        const double x2 = x * x;
        return (float) (x * (1.5707963267948966 - x2 * (0.6459640975062462 - x2 * (0.07969262624616704
                        - x2 * (0.004681754135318688 - x2 * 0.00016044118478735982)))));
    }
}

void MainOsc::reset()
{
    x = 0.0; dir = 1; sub1 = 1; sub2 = 1;
    bSine.reset (0.0f); bTri.reset (0.0f); bSquare.reset (1.0f); bPwm.reset (0.0f);
    lastShift = 0.0f; shiftIssued = 0.0f;
    lastLevel = -1.0f / 3.0f; levelIssued = 0.0f;
    lastUse = 0;
}

// A straight run of the triangle from xa to xb between the times ta and tb (fractions of this sample): smooth every
// cut of the split triangle and every step of the staircase it passes.
void MainOsc::linearPiece (double xa, double xb, float ta, float tb, const Pwm& p)
{
    if (! p.on || xa == xb) return;
    const bool rising = xb > xa;
    auto crossed = [&] (double c) { return rising ? (c >= xa && c < xb) : (c < xa && c >= xb); };
    auto ago = [&] (double c) { return clampD (1.0f - (ta + (float) ((c - xa) / (xb - xa)) * (tb - ta))); };

    const double cuts[2] = { -(double) p.cut, (double) p.cut };
    for (double c : cuts)
        if (crossed (c))
        {
            const float h = rising ? -1.0f : 1.0f;
            bPwm.step (h * p.scale * (1.0f - p.shape), ago (c));
            shiftIssued += h;
        }
    const double steps[3] = { -(double) p.step, 0.0, (double) p.step };
    for (double c : steps)
        if (crossed (c))
        {
            const float h = rising ? (2.0f / 3.0f) : (-2.0f / 3.0f);
            bPwm.step (h * p.shape, ago (c));
            levelIssued += h;
        }
}

// xPrev: where the triangle was just before the event (differs from x only after a soft-sync jump).
void MainOsc::turnRound (double speed, float d, int subMode, const Pwm& p, double xPrev)
{
    const double v = dir * speed;                                   // slope before the turn
    bTri.ramp ((float) (-2.0 * v), d);
    if (lastUse & UseMainSine)
        bSine.ramp ((float) (-v * kHalfPi * (std::cos (kHalfPi * xPrev) + std::cos (kHalfPi * x))), d);
    if (p.on)   // the split triangle turns round with the triangle (the staircase is flat there)
        bPwm.ramp ((float) (-2.0 * v) * p.scale * (1.0f - p.shape), d);

    dir = -dir;
    if (subMode == 0) bSquare.step (2.0f * (float) dir, d);
    if (dir == 1)                                                   // the square rose: count octaves down
    {
        sub1 = -sub1;
        if (subMode == 1) bSquare.step (2.0f * (float) sub1, d);
        if (sub1 == 1)
        {
            sub2 = -sub2;
            if (subMode == 2) bSquare.step (2.0f * (float) sub2, d);
        }
    }
}

void MainOsc::move (double speed, float t0, float t1, int subMode, const Pwm& p)
{
    float t = t0;
    for (int guard = 0; guard < 4 && t < t1; ++guard)
    {
        const double v = dir * speed;
        if (v == 0.0) break;
        const double xe = x + v * (double) (t1 - t);
        if (xe > 1.0 && v > 0.0)
        {
            const float tc = t + (float) ((1.0 - x) / v);
            linearPiece (x, 1.0, t, tc, p);
            x = 1.0;
            turnRound (speed, clampD (1.0f - tc), subMode, p, x);
            t = tc;
        }
        else if (xe < -1.0 && v < 0.0)
        {
            const float tc = t + (float) ((-1.0 - x) / v);
            linearPiece (x, -1.0, t, tc, p);
            x = -1.0;
            turnRound (speed, clampD (1.0f - tc), subMode, p, x);
            t = tc;
        }
        else
        {
            linearPiece (x, xe, t, t1, p);
            x = xe;
            t = t1;
        }
    }
    if (x > 1.0) x = 1.0;
    if (x < -1.0) x = -1.0;
}

void MainOsc::process (double speed, float cut, float step, float shape, int subMode, float reverseAt, int use, MainOut& out)
{
    Pwm p;
    p.on = (use & UseMainPwm) != 0;
    p.cut = cut; p.step = step; p.shape = shape;
    p.scale = -shapes::splitScale (cut);     // (upside down against the triangle: see Shapes.h)

    // An output that starts being listened to again starts clean from where the triangle is now.
    if (const int fresh = use & ~lastUse)
    {
        if (fresh & UseMainSine) bSine.reset (sineOf (x));
        if (fresh & UseMainPwm)
        {
            lastShift = shapes::splitShift ((float) x, cut);
            lastLevel = shapes::steppedOf ((float) x, step);
            const float a = p.scale * ((float) x + lastShift);
            bPwm.reset (a + shape * (lastLevel - a));
        }
    }
    lastUse = use;
    shiftIssued = 0.0f;
    levelIssued = 0.0f;

    if (reverseAt < 0.0f)
    {
        move (speed, 0.0f, 1.0f, subMode, p);
    }
    else
    {
        // Soft sync: at the sync pulse the oscillator turns round early, but only while it is moving away from the
        // middle (rising in the upper half or falling in the lower half), and it is pulled part of the way to that peak
        // (see kSoftSyncPull). An oscillator tuned a little flat of the source (or of a whole multiple, or of a simple
        // ratio such as a fifth) is pulled into step and stops beating; anything else is only nudged.
        const float d = clampD (reverseAt);
        move (speed, 0.0f, 1.0f - d, subMode, p);
        if (dir * speed > 0.0 && dir * x > 0.0)
        {
            const double xPrev = x;
            const double xNew = x + ((double) dir - x) * kSoftSyncPull;    // part of the way to the coming peak
            bTri.step ((float) (xNew - x), d);
            if (use & UseMainSine) bSine.step (sineOf (xNew) - sineOf (x), d);
            if (p.on) bPwm.step ((float) (xNew - x) * p.scale * (1.0f - shape), d);
            linearPiece (x, xNew, 1.0f - d, 1.0f - d, p);                    // cuts and steps the jump passes
            x = xNew;
            turnRound (speed, d, subMode, p, xPrev);
        }
        move (speed, 1.0f - d, 1.0f, subMode, p);
    }

    const int sq = subMode == 0 ? dir : (subMode == 1 ? sub1 : sub2);
    out.tri    = bTri.push ((float) x);
    out.square = bSquare.push ((float) sq);
    out.sine   = (use & UseMainSine) ? bSine.push (sineOf (x)) : 0.0f;

    if (p.on)
    {
        const float shift = shapes::splitShift ((float) x, cut);
        const float level = shapes::steppedOf ((float) x, step);
        // cuts and steps moved past the triangle by audio-rate width modulation: smoothed here, centred on the sample
        const float rs = shift - (lastShift + shiftIssued);
        if (std::fabs (rs) > 0.5f) bPwm.step (rs * p.scale * (1.0f - shape), 0.5f);
        const float rl = level - (lastLevel + levelIssued);
        if (std::fabs (rl) > 0.3f) bPwm.step (rl * shape, 0.5f);
        lastShift = shift;
        lastLevel = level;
        const float a = p.scale * ((float) x + shift);
        out.pwm = bPwm.push (a + shape * (level - a));
    }
    else
        out.pwm = 0.0f;
}

} // namespace tesalator010
