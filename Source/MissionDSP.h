// Mission Pre — DSP core (plain C++, no JUCE dependency)
// Humble Bexar Audio
//
// Signal path per channel (runs at the oversampled rate):
//   polarity -> DC block -> GAIN -> discrete gain stage (soft rails, a little 2nd harmonic)
//   -> TONE (tilt: low shelf down / high shelf up, pivot 800 Hz)
//   -> output transformer (low-band core saturation + gentle top-end roll-off)
//   -> OUTPUT trim -> IN/bypass crossfade with the dry signal
//
// The VU meter runs at the base rate on the plug-in's input (before GAIN).

#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace mission
{
constexpr double kPi = 3.14159265358979323846;

// ---------- sound tuning ----------
constexpr double kCeilingDbfs   = 2.0;     // rails of the gain stage (~ +24 dBu when 0 VU = -18 dBFS)
constexpr double kEvenAmount    = 0.012;   // 2nd-harmonic bias of the gain stage
constexpr double kRailKnee      = 2.6;     // rail sharpness: higher = harder clip
constexpr double kXfmrSplitHz   = 140.0;   // the output transformer saturates below this
constexpr double kXfmrDrive     = 0.9;     // transformer core limit, relative to the rails
constexpr double kXfmrKnee      = 3.0;
constexpr double kHfCornerHz    = 70000.0; // gentle top-end roll-off (1-pole)
constexpr double kDcHz          = 3.0;
constexpr double kTonePivotHz   = 800.0;
constexpr double kToneSlope     = 0.5;     // shelf slope (RBJ "S"); lower = gentler
constexpr double kPeakDb        = -3.0;    // PEAK LED lights this close to the rails
constexpr double kPeakHoldMs    = 250.0;
constexpr double kSmoothMs      = 20.0;
constexpr double kSwitchRampMs  = 15.0;

// VU ballistics (IEC 60268-17): 99 % of a step in 300 ms, ~1.25 % overshoot
constexpr double kVuDamping     = 0.8127;
constexpr double kVuNaturalHz   = 2.1504;

inline double dbToGain (double db) { return std::pow (10.0, db / 20.0); }
inline double gainToDb (double g)  { return 20.0 * std::log10 (std::max (g, 1.0e-12)); }

// Smooth symmetric limiter: linear near zero, approaches +/-1.
inline double rail (double x, double knee)
{
    return x / std::pow (1.0 + std::pow (std::abs (x), knee), 1.0 / knee);
}

// Gain stage transfer curve in rail-normalised units.
// The even term is bounded so the curve stays monotonic for any input.
inline double gainStage (double u)
{
    const double even = kEvenAmount * (u * u) / (1.0 + std::abs (u));
    return rail (u + even, kRailKnee);
}

// ---------- small building blocks ----------
struct OnePoleLP
{
    double a = 0.0, z = 0.0;
    void setup (double fc, double fs) { a = 1.0 - std::exp (-2.0 * kPi * fc / fs); }
    double process (double x) { z += a * (x - z); return z; }
    void reset() { z = 0.0; }
};

struct DcBlock
{
    double r = 0.999, x1 = 0.0, y1 = 0.0;
    void setup (double fc, double fs) { r = std::exp (-2.0 * kPi * fc / fs); }
    double process (double x) { const double y = x - x1 + r * y1; x1 = x; y1 = y; return y; }
    void reset() { x1 = y1 = 0.0; }
};

struct Biquad
{
    double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;

    double process (double x)
    {
        const double y = b0 * x + z1;
        z1 = b1 * x - a1 * y + z2;
        z2 = b2 * x - a2 * y;
        return y;
    }
    void reset() { z1 = z2 = 0.0; }

    void set (double nb0, double nb1, double nb2, double na0, double na1, double na2)
    {
        b0 = nb0 / na0; b1 = nb1 / na0; b2 = nb2 / na0; a1 = na1 / na0; a2 = na2 / na0;
    }

    // RBJ cookbook shelves
    void lowShelf (double fc, double fs, double gainDb, double slope)
    {
        const double A = std::pow (10.0, gainDb / 40.0), w = 2.0 * kPi * fc / fs;
        const double cw = std::cos (w), sw = std::sin (w);
        const double alpha = sw / 2.0 * std::sqrt ((A + 1.0 / A) * (1.0 / slope - 1.0) + 2.0);
        const double sA = 2.0 * std::sqrt (A) * alpha;
        set (A * ((A + 1) - (A - 1) * cw + sA), 2 * A * ((A - 1) - (A + 1) * cw), A * ((A + 1) - (A - 1) * cw - sA),
             (A + 1) + (A - 1) * cw + sA, -2 * ((A - 1) + (A + 1) * cw), (A + 1) + (A - 1) * cw - sA);
    }
    void highShelf (double fc, double fs, double gainDb, double slope)
    {
        const double A = std::pow (10.0, gainDb / 40.0), w = 2.0 * kPi * fc / fs;
        const double cw = std::cos (w), sw = std::sin (w);
        const double alpha = sw / 2.0 * std::sqrt ((A + 1.0 / A) * (1.0 / slope - 1.0) + 2.0);
        const double sA = 2.0 * std::sqrt (A) * alpha;
        set (A * ((A + 1) + (A - 1) * cw + sA), -2 * A * ((A - 1) + (A + 1) * cw), A * ((A + 1) + (A - 1) * cw - sA),
             (A + 1) - (A - 1) * cw + sA, 2 * ((A - 1) - (A + 1) * cw), (A + 1) - (A - 1) * cw - sA);
    }
    // 2nd-order low-pass (bilinear), used for the VU needle
    void lowPass (double fc, double fs, double q)
    {
        const double w = 2.0 * kPi * fc / fs, cw = std::cos (w), alpha = std::sin (w) / (2.0 * q);
        set ((1 - cw) / 2, 1 - cw, (1 - cw) / 2, 1 + alpha, -2 * cw, 1 - alpha);
    }
};

struct Smoother
{
    double cur = 0.0, target = 0.0, coef = 0.0;
    void setup (double ms, double fs) { coef = 1.0 - std::exp (-1.0 / (ms * 0.001 * fs)); }
    void snap (double v) { cur = target = v; }
    double next() { cur += coef * (target - cur); if (std::abs (target - cur) < 1.0e-9) cur = target; return cur; }
};

struct LinearRamp
{
    double cur = 1.0, target = 1.0, step = 0.0;
    void setup (double ms, double fs) { step = 1.0 / std::max (1.0, ms * 0.001 * fs); }
    void snap (double v) { cur = target = v; }
    double next()
    {
        if (cur < target) cur = std::min (target, cur + step);
        else if (cur > target) cur = std::max (target, cur - step);
        return cur;
    }
};

// ---------- the preamp ----------
class Preamp
{
public:
    static constexpr int kMaxChannels = 2;

    // fs = the rate process() is called at (the oversampled rate in the plug-in)
    void prepare (double fs)
    {
        sampleRate = fs;
        for (auto& c : ch)
        {
            c.dc.setup (kDcHz, fs);
            c.xfmrSplit.setup (kXfmrSplitHz, fs);
            c.hf.setup (std::min (kHfCornerHz, 0.45 * fs), fs);
        }
        gain.setup (kSmoothMs, fs);
        out.setup (kSmoothMs, fs);
        tone.setup (kSmoothMs, fs);
        polarity.setup (kSwitchRampMs, fs);
        inAmt.setup (kSwitchRampMs, fs);
        peakHoldSamples = (int) (kPeakHoldMs * 0.001 * fs);
        reset();
    }

    void reset()
    {
        for (auto& c : ch) { c.dc.reset(); c.xfmrSplit.reset(); c.hf.reset(); c.lowShelf.reset(); c.highShelf.reset(); }
        gain.snap (gain.target); out.snap (out.target); tone.snap (tone.target);
        polarity.snap (polarity.target); inAmt.snap (inAmt.target);
        currentToneDb = 1.0e9; updateTone (tone.cur);
        peakCounter = 0;
    }

    void setGainDb (double db)   { gain.target = dbToGain (db); }
    void setOutputDb (double db) { out.target = dbToGain (db); }
    void setToneDb (double db)   { tone.target = std::clamp (db, -6.0, 6.0); }
    void setPolarityInvert (bool inv) { polarity.target = inv ? -1.0 : 1.0; }
    void setEngaged (bool in)    { inAmt.target = in ? 1.0 : 0.0; }

    // Snap all smoothers to their targets (call after setting parameters on load)
    void snapParameters() { gain.snap (gain.target); out.snap (out.target); tone.snap (tone.target);
                            polarity.snap (polarity.target); inAmt.snap (inAmt.target); updateTone (tone.cur); }

    bool peakLit() const { return peakCounter > 0; }

    // In-place processing of numChannels float/double buffers.
    template <typename Sample>
    void process (Sample* const* data, int numChannels, int numSamples)
    {
        numChannels = std::min (numChannels, kMaxChannels);
        const double ceiling = dbToGain (kCeilingDbfs);
        const double invCeiling = 1.0 / ceiling;
        const double peakLevel = dbToGain (kPeakDb);
        const double xfmrLimit = kXfmrDrive;   // in rail units

        for (int i = 0; i < numSamples; ++i)
        {
            const double g = gain.next(), o = out.next(), pol = polarity.next(), mix = inAmt.next();
            const double t = tone.next();
            if ((i & 15) == 0 && std::abs (t - currentToneDb) > 1.0e-4) updateTone (t);

            for (int c = 0; c < numChannels; ++c)
            {
                auto& s = ch[c];
                const double dry = (double) data[c][i];

                if (mix <= 0.0 && inAmt.target <= 0.0)
                {
                    // fully bypassed: keep the filters running so engaging is click-free,
                    // but pass the input through bit for bit
                    runWet (s, dry, g, o, pol, invCeiling, ceiling, xfmrLimit, peakLevel, false);
                    continue;
                }

                const double wet = runWet (s, dry, g, o, pol, invCeiling, ceiling, xfmrLimit, peakLevel, true);
                data[c][i] = (Sample) (mix >= 1.0 ? wet : dry + mix * (wet - dry));
            }
            if (peakCounter > 0) --peakCounter;
        }
    }

private:
    struct Channel
    {
        DcBlock dc;
        OnePoleLP xfmrSplit, hf;
        Biquad lowShelf, highShelf;
    };

    double runWet (Channel& s, double x, double g, double o, double pol, double invCeiling, double ceiling,
                   double xfmrLimit, double peakLevel, bool countPeak)
    {
        double u = s.dc.process (x * pol) * g * invCeiling;           // rail units
        if (countPeak && std::abs (u) > peakLevel) peakCounter = peakHoldSamples;
        double y = gainStage (u);

        y = s.highShelf.process (s.lowShelf.process (y));             // TONE

        const double lo = s.xfmrSplit.process (y);                    // output transformer
        const double hi = y - lo;
        y = hi + xfmrLimit * rail (lo / xfmrLimit, kXfmrKnee);
        y = s.hf.process (y);

        return y * ceiling * o;
    }

    void updateTone (double t)
    {
        currentToneDb = t;
        for (auto& c : ch)
        {
            c.lowShelf.lowShelf (kTonePivotHz, sampleRate, -t, kToneSlope);
            c.highShelf.highShelf (kTonePivotHz, sampleRate, t, kToneSlope);
        }
    }

    Channel ch[kMaxChannels];
    double sampleRate = 192000.0;
    Smoother gain, out, tone;
    LinearRamp polarity, inAmt;
    double currentToneDb = 0.0;
    int peakCounter = 0, peakHoldSamples = 0;
};

// ---------- VU meter (input) ----------
// Full-wave average, scaled so a sine reads its RMS, through 2nd-order needle mechanics.
class VuMeter
{
public:
    void prepare (double fs)
    {
        needle.lowPass (kVuNaturalHz, fs, 1.0 / (2.0 * kVuDamping));
        needle.reset();
    }
    void setReferenceDbfs (double refDbfs) { refRms = dbToGain (refDbfs); }
    void reset() { needle.reset(); }

    // feed one sample of rectified level (|x|, max across channels)
    void push (double absLevel)
    {
        constexpr double kAvgToRms = kPi / (2.0 * 1.4142135623730951);   // 1.1107
        value = needle.process (absLevel * kAvgToRms);
    }

    // needle position in VU dB (0 VU = reference). Can go below the scale.
    double readingVu() const { return gainToDb (std::max (value, 0.0) / refRms); }
    double rawValue() const { return value; }

private:
    Biquad needle;
    double refRms = dbToGain (-18.0);
    double value = 0.0;
};

} // namespace mission
