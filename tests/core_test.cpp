// Mission Pre — DSP core tests (no JUCE needed)
#include "../Source/MissionDSP.h"
#include <cstdio>
#include <vector>
#include <string>

using namespace mission;

static int failures = 0, checks = 0;
static void check (bool ok, const std::string& what, double value)
{
    ++checks;
    std::printf ("%s  %-58s %10.4f\n", ok ? "PASS" : "FAIL", what.c_str(), value);
    if (! ok) ++failures;
}

struct Settings { double gain = 0, tone = 0, out = 0; bool inv = false, in = true; };

static Preamp makePre (double fs, const Settings& s)
{
    Preamp p;
    p.setGainDb (s.gain); p.setToneDb (s.tone); p.setOutputDb (s.out);
    p.setPolarityInvert (s.inv); p.setEngaged (s.in);
    p.prepare (fs);
    p.snapParameters();
    return p;
}

// Runs a sine through the preamp; returns output samples after settling.
static std::vector<double> runSine (double fs, double freq, double ampDbfs, const Settings& s,
                                    double settleSec = 0.5, double measureSec = 1.0)
{
    Preamp p = makePre (fs, s);
    const int nSettle = (int) (settleSec * fs), nMeas = (int) (measureSec * fs);
    std::vector<double> buf (nSettle + nMeas);
    const double a = dbToGain (ampDbfs);
    for (size_t i = 0; i < buf.size(); ++i) buf[i] = a * std::sin (2.0 * kPi * freq * (double) i / fs);
    double* ptr[1] = { buf.data() };
    p.process (ptr, 1, (int) buf.size());
    return std::vector<double> (buf.begin() + nSettle, buf.end());
}

// amplitude of a harmonic via correlation over the whole (integer-cycle) window
static double harmonicAmp (const std::vector<double>& y, double fs, double freq, int startIndex)
{
    double re = 0, im = 0;
    for (size_t i = 0; i < y.size(); ++i)
    {
        const double ph = 2.0 * kPi * freq * (double) (i + startIndex) / fs;
        re += y[i] * std::cos (ph); im += y[i] * std::sin (ph);
    }
    return 2.0 * std::sqrt (re * re + im * im) / (double) y.size();
}

static double gainAt (double fs, double f, const Settings& s, double level = -40.0)
{
    auto y = runSine (fs, f, level, s, f < 50 ? 1.5 : 0.5, f < 50 ? 2.0 : 1.0);
    return gainToDb (harmonicAmp (y, fs, f, (int) ((f < 50 ? 1.5 : 0.5) * fs)) / dbToGain (level));
}

static double thd (double fs, double f, double level, const Settings& s, double* h2 = nullptr, double* h3 = nullptr)
{
    const int start = (int) (0.5 * fs);
    auto y = runSine (fs, f, level, s);
    const double fund = harmonicAmp (y, fs, f, start);
    double sum = 0;
    for (int k = 2; k <= 9; ++k)
    {
        const double hk = harmonicAmp (y, fs, f * k, start);
        if (k == 2 && h2) *h2 = hk / fund;
        if (k == 3 && h3) *h3 = hk / fund;
        sum += hk * hk;
    }
    return 100.0 * std::sqrt (sum) / fund;
}

int main()
{
    const double fs = 192000.0;   // 4x oversampled 48 kHz, as in the plug-in
    Settings flat;

    std::printf ("--- unity / frequency response (GAIN 0, TONE 0) ---\n");
    check (std::abs (gainAt (fs, 1000, flat)) < 0.05, "1 kHz gain at unity (dB)", gainAt (fs, 1000, flat));
    double worst = 0;
    for (double f : { 20.0, 30.0, 50.0, 100.0, 300.0, 1000.0, 3000.0, 10000.0, 15000.0, 20000.0 })
        worst = std::max (worst, std::abs (gainAt (fs, f, flat)));
    check (worst < 0.5, "flat within +/-0.5 dB, 20 Hz - 20 kHz (worst dB)", worst);

    std::printf ("--- GAIN and OUTPUT accuracy ---\n");
    Settings g12; g12.gain = 12;
    check (std::abs (gainAt (fs, 1000, g12, -50) - 12) < 0.1, "GAIN +12 dB at -50 dBFS (dB)", gainAt (fs, 1000, g12, -50));
    Settings gm12; gm12.gain = -12;
    check (std::abs (gainAt (fs, 1000, gm12) + 12) < 0.1, "GAIN -12 dB (dB)", gainAt (fs, 1000, gm12));
    Settings o6; o6.out = -6;
    check (std::abs (gainAt (fs, 1000, o6) + 6) < 0.1, "OUTPUT -6 dB (dB)", gainAt (fs, 1000, o6));

    std::printf ("--- harmonic character ---\n");
    double h2, h3;
    const double thdNominal = thd (fs, 1000, -15, flat, &h2, &h3);   // -18 dBFS RMS sine
    check (thdNominal < 0.15, "THD at 0 VU, GAIN 0 (%)", thdNominal);
    check (h2 > h3, "  2nd harmonic leads at nominal (h2/h3)", h2 / std::max (h3, 1e-12));
    Settings g18; g18.gain = 18;
    const double thdDriven = thd (fs, 1000, -15, g18, &h2, &h3);
    check (thdDriven > 1.0 && thdDriven < 15.0, "THD driven, GAIN +18 (%)", thdDriven);
    check (h2 > 0.0005, "  2nd harmonic present when driven (ratio)", h2);
    check (h3 > 0.005, "  3rd harmonic present when driven (ratio)", h3);
    Settings g6; g6.gain = 6;
    const double lfThd = thd (fs, 50, -15, g6), mfThd = thd (fs, 1000, -15, g6);
    check (lfThd > mfThd * 1.3, "transformer: 50 Hz THD > 1 kHz THD at GAIN +6 (ratio)", lfThd / mfThd);
    {
        auto y = runSine (fs, 1000, 0.0, Settings { 30 });
        double pk = 0; for (double v : y) pk = std::max (pk, std::abs (v));
        check (pk < dbToGain (kCeilingDbfs) * 1.2, "rails hold at GAIN +30, 0 dBFS in (peak)", pk);
    }

    std::printf ("--- TONE (tilt) ---\n");
    Settings bright; bright.tone = 5;
    Settings dark;   dark.tone = -5;
    check (gainAt (fs, 10000, bright) > 3.5 && gainAt (fs, 10000, bright) < 5.5, "TONE +5: 10 kHz (dB)", gainAt (fs, 10000, bright));
    check (gainAt (fs, 50, bright) < -3.5 && gainAt (fs, 50, bright) > -5.5, "TONE +5: 50 Hz (dB)", gainAt (fs, 50, bright));
    check (std::abs (gainAt (fs, 800, bright)) < 1.0, "TONE +5: 800 Hz pivot (dB)", gainAt (fs, 800, bright));
    check (gainAt (fs, 10000, dark) < -3.5, "TONE -5: 10 kHz (dB)", gainAt (fs, 10000, dark));
    check (gainAt (fs, 50, dark) > 3.5, "TONE -5: 50 Hz (dB)", gainAt (fs, 50, dark));

    std::printf ("--- switches ---\n");
    {
        Settings inv; inv.inv = true;
        auto a = runSine (fs, 1000, -30, flat), b = runSine (fs, 1000, -30, inv);
        double err = 0; for (size_t i = 0; i < a.size(); ++i) err = std::max (err, std::abs (a[i] + b[i]));
        check (err < 1e-4, "polarity flips the output (max |a+b|, even harmonics stay)", err);
    }
    {
        Settings off; off.in = false; off.gain = 24; off.tone = 5;
        Preamp p = makePre (fs, off);
        std::vector<double> x (48000), y;
        for (size_t i = 0; i < x.size(); ++i) x[i] = 0.5 * std::sin (0.031 * (double) i) + 0.2 * std::sin (0.0007 * (double) i * i * 0.001);
        y = x; double* ptr[1] = { y.data() };
        p.process (ptr, 1, (int) y.size());
        double err = 0; for (size_t i = 0; i < x.size(); ++i) err = std::max (err, std::abs (x[i] - y[i]));
        check (err == 0.0, "IN off is bit-exact bypass (max error)", err);
    }
    {
        // engaging IN ramps instead of jumping
        Settings off; off.in = false; off.gain = 12;
        Preamp p = makePre (fs, off);
        std::vector<double> y (4000, 0.25);
        p.setEngaged (true);
        double* ptr[1] = { y.data() };
        p.process (ptr, 1, (int) y.size());
        double jump = 0; for (size_t i = 1; i < y.size(); ++i) jump = std::max (jump, std::abs (y[i] - y[i - 1]));
        check (jump < 0.01, "IN on is click-free (largest step)", jump);
    }

    std::printf ("--- PEAK LED ---\n");
    {
        Preamp p = makePre (fs, flat);
        std::vector<double> y (19200);
        for (size_t i = 0; i < y.size(); ++i) y[i] = dbToGain (-15) * std::sin (2 * kPi * 1000 * (double) i / fs);
        double* ptr[1] = { y.data() }; p.process (ptr, 1, (int) y.size());
        check (! p.peakLit(), "PEAK off at 0 VU, GAIN 0", 0);
        Preamp q = makePre (fs, Settings { 18 });
        for (size_t i = 0; i < y.size(); ++i) y[i] = dbToGain (-15) * std::sin (2 * kPi * 1000 * (double) i / fs);
        q.process (ptr, 1, (int) y.size());
        check (q.peakLit(), "PEAK on when driven 18 dB", 1);
    }

    std::printf ("--- VU meter ---\n");
    for (double vfs : { 44100.0, 48000.0, 96000.0 })
    {
        VuMeter vu; vu.prepare (vfs); vu.setReferenceDbfs (-18.0);
        const double a = dbToGain (-18.0) * 1.4142135623730951;   // sine with RMS = -18 dBFS
        double maxV = 0, t99 = -1;
        const int n = (int) (2.0 * vfs);
        double finalReading = 0;
        // steady value for normalising the step response
        for (int i = 0; i < n; ++i)
        {
            vu.push (std::abs (a * std::sin (2.0 * kPi * 1000.0 * i / vfs)));
            maxV = std::max (maxV, vu.rawValue());
            if (t99 < 0 && vu.rawValue() >= 0.99 * dbToGain (-18.0)) t99 = i / vfs;
            if (i == n - 1) finalReading = vu.readingVu();
        }
        char label[96];
        std::snprintf (label, sizeof label, "VU @%gk: -18 dBFS sine reads 0 VU", vfs / 1000);
        check (std::abs (finalReading) < 0.1, label, finalReading);
        std::snprintf (label, sizeof label, "VU @%gk: 99 %% rise time (s)", vfs / 1000);
        check (t99 > 0.27 && t99 < 0.33, label, t99);
        std::snprintf (label, sizeof label, "VU @%gk: overshoot (%%)", vfs / 1000);
        const double over = 100.0 * (maxV / dbToGain (-18.0) - 1.0);
        check (over > 0.5 && over < 2.0, label, over);
    }

    std::printf ("--- stability ---\n");
    for (double rate : { 88200.0, 96000.0, 176400.0, 192000.0, 384000.0, 768000.0 })
    {
        bool ok = true; double pk = 0;
        for (Settings s : { Settings { 30, 6, 12 }, Settings { -12, -6, -24 }, Settings { 30, -6, 12, true } })
        {
            Preamp p = makePre (rate, s);
            std::vector<double> y ((size_t) (rate * 0.3));
            unsigned r = 1;
            for (auto& v : y) { r = r * 1664525u + 1013904223u; v = ((double) (r >> 8) / 8388608.0 - 1.0) * 4.0; }
            double* ptr[1] = { y.data() }; p.process (ptr, 1, (int) y.size());
            for (double v : y) { if (! std::isfinite (v)) ok = false; pk = std::max (pk, std::abs (v)); }
        }
        char label[96]; std::snprintf (label, sizeof label, "finite and bounded at %g Hz, extreme settings (peak)", rate);
        check (ok && pk < 20.0, label, pk);
    }

    std::printf ("\n%d of %d checks passed\n", checks - failures, checks);
    return failures == 0 ? 0 : 1;
}
