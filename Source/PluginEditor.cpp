// HB500 — faceplate
// Humble Bexar Audio
//
// All artwork is drawn live in code: the plate (polished enamel or brushed metal), the rack slot and its
// neighbouring modules, screen-printed lettering, knob scales, screws, knobs, LEDs, buttons and the VU.
// Colours for each finish: ui::palette().  Plate textures: ui::makePlate().  Positions: namespace geo.

#include "PluginEditor.h"
#include "HB500Fonts.h"
#include "BexarLogo.h"

using namespace juce;

// =====================================================================================  geometry
namespace geo
{
    constexpr float W = (float) HB500Editor::kBaseW, H = (float) HB500Editor::kBaseH;
    const Rectangle<float> plate { 12.0f, 6.0f, 276.0f, 828.0f };
    const Point<float> screws[4] = { { 30, 22 }, { 270, 22 }, { 30, 818 }, { 270, 818 } };
    constexpr float screwR = 6.5f;

    const Rectangle<int> vu { 40, 104, 220, 146 };
    const Rectangle<int> peak { 112, 260, 76, 18 };

    constexpr float gainCx = 150, gainCy = 378, gainR = 46;
    constexpr float toneCx = 150, toneCy = 528, toneR = 30;
    constexpr float outCx  = 150, outCy  = 640, outR  = 21;

    const Rectangle<int> gainReadout { 118, 448, 64, 17 };
    const Rectangle<int> toneReadout { 108, 570, 84, 17 };
    const Rectangle<int> outReadout  { 118, 686, 64, 17 };

    const Rectangle<int> phaseBtn { 92, 728, 36, 26 };
    const Rectangle<int> inBtn    { 172, 728, 36, 26 };

    const Rectangle<int> finish { 26, 770, 212, 24 };
    const Rectangle<int> help   { 240, 771, 24, 22 };

    constexpr float startAngle = -MathConstants<float>::pi * 150.0f / 180.0f;
    constexpr float endAngle   =  MathConstants<float>::pi * 150.0f / 180.0f;
}

// =====================================================================================  ui helpers
namespace ui
{
    struct Palette
    {
        Colour base;        // plate
        Colour ink;         // screen-printed lettering
        Colour inkSoft;     // secondary lettering
        Colour accent;      // red marks on the scales
        Colour capHi, capLo;// knob cap metal
        Colour screwHi, screwLo;
        bool enamel = false, worn = false;
    };

    Palette palette (Finish f)
    {
        Palette p;
        switch (f)
        {
            case Finish::glacierBlue:
                p.base = Colour (0xffa9c3d4); p.ink = Colour (0xff0f1e2c); p.inkSoft = Colour (0xff2c4356);
                p.accent = Colour (0xffb3281d); p.capHi = Colour (0xfff1f5f8); p.capLo = Colour (0xff8a9aa8);
                p.screwHi = Colour (0xffeef2f5); p.screwLo = Colour (0xff7b8792); break;
            case Finish::pecan:
                p.base = Colour (0xff7e5235); p.ink = Colour (0xfff6ebdc); p.inkSoft = Colour (0xffe2cdb4);
                p.accent = Colour (0xffffc98a); p.capHi = Colour (0xffe6c49a); p.capLo = Colour (0xff86593a);
                p.screwHi = Colour (0xffe6e1da); p.screwLo = Colour (0xff76695f); break;
            case Finish::enamelBlack:
                p.base = Colour (0xff0c0c0e); p.ink = Colour (0xfff1eadb); p.inkSoft = Colour (0xffb9b2a4);
                p.accent = Colour (0xffe0483a); p.capHi = Colour (0xffeef0f2); p.capLo = Colour (0xff8d9196);
                p.screwHi = Colour (0xffe9ebee); p.screwLo = Colour (0xff6f7378); p.enamel = true; break;
            case Finish::enamelCream:
                p.base = Colour (0xffe9dfc6); p.ink = Colour (0xff1d1914); p.inkSoft = Colour (0xff4a4238);
                p.accent = Colour (0xffb3281d); p.capHi = Colour (0xfff2f3f4); p.capLo = Colour (0xff8f9398);
                p.screwHi = Colour (0xfff0f1f2); p.screwLo = Colour (0xff7a7e83); p.enamel = true; break;
            case Finish::silver:
                p.base = Colour (0xffc6c8cb); p.ink = Colour (0xff111111); p.inkSoft = Colour (0xff2e2e2e);
                p.accent = Colour (0xffb0261c); p.capHi = Colour (0xfff2f3f4); p.capLo = Colour (0xff92969b);
                p.screwHi = Colour (0xffeceef0); p.screwLo = Colour (0xff7d8186); break;
            case Finish::gunmetalBlue:
                p.base = Colour (0xff3d4a5b); p.ink = Colour (0xfff3f4f6); p.inkSoft = Colour (0xffc3cad3);
                p.accent = Colour (0xffff6f55); p.capHi = Colour (0xff9fb0c4); p.capLo = Colour (0xff3c4858);
                p.screwHi = Colour (0xffc9d2dc); p.screwLo = Colour (0xff4d5866); break;
            case Finish::burntOrange:
                p.base = Colour (0xffb0521f); p.ink = Colour (0xfffbf4ea); p.inkSoft = Colour (0xfff1d6bd);
                p.accent = Colour (0xffffe3a1); p.capHi = Colour (0xffe9c79a); p.capLo = Colour (0xff8a5a2e);
                p.screwHi = Colour (0xffe8e4de); p.screwLo = Colour (0xff7a7069); break;
            case Finish::vintage:
                p.base = Colour (0xffb9a06e); p.ink = Colour (0xff2e1f0e); p.inkSoft = Colour (0xff4a3519);
                p.accent = Colour (0xff8e2b1a); p.capHi = Colour (0xfff0dcae); p.capLo = Colour (0xff8f7442);
                p.screwHi = Colour (0xffe2d4b4); p.screwLo = Colour (0xff75613d); p.worn = true; break;
        }
        return p;
    }

    // ---------------------------------------------------------------- fonts (Fira Sans, SIL OFL)
    Typeface::Ptr typeface (int weight)
    {
        static Typeface::Ptr bold   = Typeface::createSystemTypefaceFor (HB500Fonts::FiraSansBold_ttf,     HB500Fonts::FiraSansBold_ttfSize);
        static Typeface::Ptr semi   = Typeface::createSystemTypefaceFor (HB500Fonts::FiraSansSemiBold_ttf, HB500Fonts::FiraSansSemiBold_ttfSize);
        static Typeface::Ptr medium = Typeface::createSystemTypefaceFor (HB500Fonts::FiraSansMedium_ttf,   HB500Fonts::FiraSansMedium_ttfSize);
        return weight >= 700 ? bold : weight >= 600 ? semi : medium;
    }

    Font font (float height, int weight = 700, float kerning = 0.0f)
    {
        return Font (FontOptions (typeface (weight)).withHeight (height).withKerningFactor (kerning));
    }

    void printText (Graphics& g, const String& text, Rectangle<float> r, Font f, Colour c,
                    Justification j = Justification::centred, bool enamel = true)
    {
        g.setFont (f);
        if (! enamel)   // a faint shadow under ink on metal
        {
            g.setColour (Colours::black.withAlpha (c.getPerceivedBrightness() > 0.5f ? 0.35f : 0.08f));
            g.drawText (text, r.translated (0.0f, 0.6f), j, false);
        }
        g.setColour (c);
        g.drawText (text, r, j, false);
    }

    // ---------------------------------------------------------------- textures
    struct ValueNoise
    {
        int gw, gh; std::vector<float> v;
        ValueNoise (int w, int h, float cell, int64 seed)
        {
            gw = (int) (w / cell) + 2; gh = (int) (h / cell) + 2; cellSize = cell;
            Random r (seed); v.resize ((size_t) (gw * gh));
            for (auto& x : v) x = r.nextFloat() * 2.0f - 1.0f;
        }
        float at (float x, float y) const
        {
            const float fx = x / cellSize, fy = y / cellSize;
            const int ix = (int) fx, iy = (int) fy;
            const float tx = fx - (float) ix, ty = fy - (float) iy;
            const float sx = tx * tx * (3 - 2 * tx), sy = ty * ty * (3 - 2 * ty);
            auto g = [this] (int a, int b) { return v[(size_t) (jlimit (0, gh - 1, b) * gw + jlimit (0, gw - 1, a))]; };
            const float a = g (ix, iy) + (g (ix + 1, iy) - g (ix, iy)) * sx;
            const float b = g (ix, iy + 1) + (g (ix + 1, iy + 1) - g (ix, iy + 1)) * sx;
            return a + (b - a) * sy;
        }
        float cellSize = 8;
    };

    static inline float smoothstep (float a, float b, float x)
    {
        const float t = jlimit (0.0f, 1.0f, (x - a) / (b - a));
        return t * t * (3.0f - 2.0f * t);
    }
    static inline float softbox (float s, float halfWidth, float soft)
    {
        return smoothstep (-halfWidth - soft, -halfWidth + soft, s) * (1.0f - smoothstep (halfWidth - soft, halfWidth + soft, s));
    }

    static inline uint8 clamp8 (float v) { return (uint8) jlimit (0, 255, roundToInt (v)); }

    // The plate texture at pixel size w x h.
    Image makePlate (Finish f, int w, int h)
    {
        const Palette p = palette (f);
        Image img (Image::ARGB, w, h, false);
        Image::BitmapData bd (img, Image::BitmapData::writeOnly);
        const float k = (float) w / geo::plate.getWidth();        // pixels per base unit
        Random rng (1234 + (int) f);

        const float br = p.base.getFloatRed() * 255, bgc = p.base.getFloatGreen() * 255, bb = p.base.getFloatBlue() * 255;

        if (p.enamel)
        {
            // Polished enamel (black or cream): deep base, orange-peel ripple, two soft-box reflections, a warm floor bounce.
            ValueNoise peel (w, h, 5.0f * k, 77), peelBig (w, h, 40.0f * k, 78);
            const bool light = p.base.getPerceivedBrightness() > 0.5f;
            const float gloss = light ? 0.32f : 1.0f;          // a light enamel shows reflections more softly
            for (int y = 0; y < h; ++y)
            {
                const float fy = (float) y / (float) h;
                for (int x = 0; x < w; ++x)
                {
                    const float fx = (float) x / (float) w;
                    // two soft-box reflections along a diagonal: crisp-edged but feathered, with a haze around them
                    const float aspect = (float) w / (float) h;
                    const float s1 = (fy - 0.17f) - 1.2f * (fx - 0.5f) * aspect;
                    const float s2 = (fy - 0.58f) - 1.2f * (fx - 0.5f) * aspect;
                    const float ripple = 0.004f * peel.at ((float) x, (float) y);      // orange peel wobbles the edges
                    float add = 78.0f * softbox (s1 + ripple, 0.040f, 0.012f) * (0.45f + 0.55f * fx)
                              + 16.0f * std::exp (-std::pow (s1 / 0.13f, 2.0f))
                              + 26.0f * softbox (s2 + ripple, 0.010f, 0.005f) * (0.35f + 0.65f * fx)
                              + 7.0f * std::exp (-std::pow (s2 / 0.08f, 2.0f));
                    // gloss falling off from the top, a faint warm bounce at the bottom
                    add += 14.0f * std::exp (-fy * 7.0f) + 6.0f * std::exp (-(1.0f - fy) * 14.0f);
                    add *= gloss;
                    if (light)   // cream: a gentle shade toward the bottom and edges, so the gloss reads as depth
                    {
                        const float ex = jmin (fx, 1.0f - fx) * (float) w / k, ey = jmin (fy, 1.0f - fy) * (float) h / k;
                        add -= 10.0f * fy + 9.0f * (1.0f - jlimit (0.0f, 1.0f, jmin (ex, ey) / 10.0f));
                    }
                    // fine orange-peel texture
                    add += peel.at ((float) x, (float) y) * 1.4f + peelBig.at ((float) x, (float) y) * 1.0f;
                    bd.setPixelColour (x, y, Colour (clamp8 (br + add * 0.97f), clamp8 (bgc + add), clamp8 (bb + add * 1.07f)));
                }
            }
        }
        else
        {
            // Brushed metal, grain running vertically along the module.
            std::vector<float> column ((size_t) w), grain ((size_t) w, 0.0f);
            for (auto& c : column) c = rng.nextFloat() * 2.0f - 1.0f;
            for (int pass = 0; pass < 2; ++pass)                     // soften streak widths
                for (int x = 1; x < w - 1; ++x)
                    column[(size_t) x] = 0.25f * column[(size_t) x - 1] + 0.5f * column[(size_t) x] + 0.25f * column[(size_t) x + 1];

            ValueNoise blotch (w, h, 26.0f * k, 91), wear (w, h, 9.0f * k, 92);
            const float contrast = f == Finish::gunmetalBlue ? 0.9f : f == Finish::vintage ? 0.75f : 1.0f;

            for (int y = 0; y < h; ++y)
            {
                const float fy = (float) y / (float) h;
                for (int x = 0; x < w; ++x)
                {
                    auto& gr = grain[(size_t) x];
                    gr = 0.93f * gr + 0.07f * (rng.nextFloat() * 2.0f - 1.0f) * 3.2f;    // vertical streaks
                    float l = 1.0f + contrast * (0.055f * column[(size_t) x] + 0.05f * gr);
                    l *= 1.0f + 0.045f * (1.0f - fy) - 0.03f * fy;                     // light from above
                    // anisotropic highlight band across the module
                    l *= 1.0f + 0.07f * std::exp (-std::pow ((fy - 0.34f) / 0.12f, 2.0f));
                    float r = br * l, gg = bgc * l, b = bb * l;

                    if (p.worn)
                    {
                        // darker, rubbed edges and a light patina
                        const float ex = jmin ((float) x, (float) (w - 1 - x)) / k, ey = jmin ((float) y, (float) (h - 1 - y)) / k;
                        const float edge = jmin (ex, ey);
                        const float dark = std::pow (1.0f - jlimit (0.0f, 1.0f, edge / 14.0f), 1.5f) * (0.6f + 0.4f * wear.at ((float) x, (float) y));
                        r *= 1.0f - 0.40f * dark; gg *= 1.0f - 0.44f * dark; b *= 1.0f - 0.50f * dark;
                        const float pat = jlimit (0.0f, 1.0f, (blotch.at ((float) x, (float) y) - 0.35f) * 2.0f) * 0.07f;
                        r += (120 - r) * pat; gg += (118 - gg) * pat; b += (84 - b) * pat;
                    }
                    bd.setPixelColour (x, y, Colour (clamp8 (r), clamp8 (gg), clamp8 (b)));
                }
            }
        }
        return img;
    }

    // ---------------------------------------------------------------- screws
    void drawScrew (Graphics& g, Point<float> c, float r, float angle, const Palette& p)
    {
        // countersink shadow
        g.setColour (Colours::black.withAlpha (0.45f));
        g.fillEllipse (Rectangle<float> (r * 2.3f, r * 2.3f).withCentre (c.translated (0.4f, 0.9f)));
        ColourGradient head (p.screwHi, c.x - r * 0.6f, c.y - r * 0.8f, p.screwLo, c.x + r * 0.6f, c.y + r * 0.9f, false);
        head.addColour (0.5, p.screwHi.interpolatedWith (p.screwLo, 0.45f));
        g.setGradientFill (head);
        g.fillEllipse (Rectangle<float> (r * 2, r * 2).withCentre (c));
        g.setColour (Colours::white.withAlpha (0.35f));
        g.drawEllipse (Rectangle<float> (r * 2 - 1.2f, r * 2 - 1.2f).withCentre (c), 0.7f);
        g.setColour (Colours::black.withAlpha (0.5f));
        g.drawEllipse (Rectangle<float> (r * 2, r * 2).withCentre (c), 0.6f);

        // Phillips recess
        Path cross;
        const float a = r * 0.62f, t = r * 0.17f;
        cross.addRoundedRectangle (-a, -t, 2 * a, 2 * t, t * 0.6f);
        cross.addRoundedRectangle (-t, -a, 2 * t, 2 * a, t * 0.6f);
        cross.applyTransform (AffineTransform::rotation (angle).translated (c));
        g.setColour (Colours::black.withAlpha (0.72f));
        g.fillPath (cross);
        g.setColour (Colours::white.withAlpha (0.28f));
        g.strokePath (cross, PathStrokeType (0.5f), AffineTransform::translation (0.35f, 0.5f));
    }

    // ---------------------------------------------------------------- knob scale printing
    void drawScale (Graphics& g, Point<float> c, float rIn, float rOut, int numTicks, int majorEvery,
                    const Palette& p, float width = 1.2f)
    {
        for (int i = 0; i < numTicks; ++i)
        {
            const float t = (float) i / (float) (numTicks - 1);
            const float a = geo::startAngle + t * (geo::endAngle - geo::startAngle);
            const bool major = (i % majorEvery) == 0;
            const float r0 = major ? rIn : rIn + (rOut - rIn) * 0.45f;
            const Point<float> d (std::sin (a), -std::cos (a));
            g.setColour (p.ink.withAlpha (major ? 1.0f : 0.8f));
            g.drawLine ({ c + d * r0, c + d * rOut }, major ? width : width * 0.7f);
        }
    }

    void drawScaleLabel (Graphics& g, Point<float> c, float r, float t, const String& text, Font f, Colour col)
    {
        const float a = geo::startAngle + t * (geo::endAngle - geo::startAngle);
        const Point<float> pos = c + Point<float> (std::sin (a), -std::cos (a)) * r;
        g.setFont (f); g.setColour (col);
        g.drawText (text, Rectangle<float> (40, 14).withCentre (pos), Justification::centred, false);
    }
}

// =====================================================================================  knobs
class KnobLook : public LookAndFeel_V4
{
public:
    ui::Palette pal = ui::palette (kDefaultFinish);

    void drawRotarySlider (Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, Slider&) override
    {
        const auto b = Rectangle<float> ((float) x, (float) y, (float) w, (float) h);
        const float R = jmin (b.getWidth(), b.getHeight()) * 0.5f - 6.0f;
        const Point<float> c = b.getCentre();
        const float angle = a0 + pos * (a1 - a0);

        // soft drop shadow on the plate
        for (int i = 6; i >= 1; --i)
        {
            g.setColour (Colours::black.withAlpha (0.07f));
            g.fillEllipse (Rectangle<float> ((R + (float) i) * 2, (R + (float) i) * 2).withCentre (c.translated (1.5f, 3.5f)));
        }

        // black knurled skirt
        ColourGradient skirt (Colour (0xff3a3a3c), c.x - R * 0.6f, c.y - R * 0.8f, Colour (0xff040404), c.x + R * 0.5f, c.y + R, false);
        g.setGradientFill (skirt);
        g.fillEllipse (Rectangle<float> (R * 2, R * 2).withCentre (c));

        const int teeth = R > 35 ? 72 : R > 25 ? 54 : 40;
        for (int i = 0; i < teeth; ++i)
        {
            const float a = angle + (float) i * MathConstants<float>::twoPi / (float) teeth;
            const Point<float> d (std::sin (a), -std::cos (a));
            const float light = 0.5f + 0.5f * std::cos (a + MathConstants<float>::pi * 0.25f);   // lit from the top left
            g.setColour (Colours::white.withAlpha (0.05f + 0.20f * light * light));
            g.drawLine ({ c + d * (R * 0.88f), c + d * (R - 0.4f) }, jmax (0.7f, R * 0.028f));
        }
        g.setColour (Colours::black.withAlpha (0.8f));
        g.drawEllipse (Rectangle<float> (R * 2, R * 2).withCentre (c), 0.8f);

        // skirt top step
        ColourGradient step (Colour (0xff2c2c2e), c.x, c.y - R * 0.85f, Colour (0xff0b0b0b), c.x, c.y + R * 0.85f, false);
        g.setGradientFill (step);
        g.fillEllipse (Rectangle<float> (R * 1.72f, R * 1.72f).withCentre (c));
        g.setColour (Colours::white.withAlpha (0.14f));
        g.drawEllipse (Rectangle<float> (R * 1.72f, R * 1.72f).withCentre (c), 0.7f);

        // pointer line on the skirt
        const Point<float> d (std::sin (angle), -std::cos (angle));
        g.setColour (Colour (0xfff4efe4));
        g.drawLine ({ c + d * (R * 0.64f), c + d * (R * 0.96f) }, jmax (1.4f, R * 0.075f));

        // machined aluminium cap
        const float cr = R * 0.6f;
        ColourGradient cap (pal.capHi, c.x - cr * 0.7f, c.y - cr * 0.9f, pal.capLo, c.x + cr * 0.7f, c.y + cr * 0.9f, false);
        cap.addColour (0.55, pal.capHi.interpolatedWith (pal.capLo, 0.55f));
        g.setGradientFill (cap);
        g.fillEllipse (Rectangle<float> (cr * 2, cr * 2).withCentre (c));

        // concentric machining
        for (float rr = cr - 0.8f; rr > 1.0f; rr -= 1.15f)
        {
            g.setColour (((int) (rr * 3.0f) % 2) ? Colours::white.withAlpha (0.06f) : Colours::black.withAlpha (0.05f));
            g.drawEllipse (Rectangle<float> (rr * 2, rr * 2).withCentre (c), 0.55f);
        }
        // conic sheen (fixed to the light, doesn't turn)
        auto wedge = [&] (float centreAngle, float span, Colour col)
        {
            Path pth;
            pth.addPieSegment (Rectangle<float> (cr * 2, cr * 2).withCentre (c), centreAngle - span, centreAngle + span, 0.0f);
            g.setColour (col); g.fillPath (pth);
        };
        const float pi = MathConstants<float>::pi;
        wedge (-pi * 0.25f, 0.30f, Colours::white.withAlpha (0.22f));
        wedge ( pi * 0.75f, 0.26f, Colours::white.withAlpha (0.14f));
        wedge ( pi * 0.25f, 0.30f, Colours::black.withAlpha (0.10f));
        wedge (-pi * 0.75f, 0.30f, Colours::black.withAlpha (0.08f));

        g.setColour (Colours::black.withAlpha (0.55f));
        g.drawEllipse (Rectangle<float> (cr * 2, cr * 2).withCentre (c), 0.8f);
        g.setColour (Colours::white.withAlpha (0.35f));
        Path rim; rim.addCentredArc (c.x, c.y, cr - 0.9f, cr - 0.9f, 0.0f, -pi * 0.8f, pi * 0.1f, true);
        g.strokePath (rim, PathStrokeType (0.7f));

        // engraved indicator groove on the cap
        g.setColour (Colours::black.withAlpha (0.55f));
        g.drawLine ({ c + d * (cr * 0.35f), c + d * (cr * 0.92f) }, jmax (1.0f, R * 0.045f));
        g.setColour (Colours::white.withAlpha (0.35f));
        g.drawLine ({ c + d * (cr * 0.35f) + Point<float> (0.5f, 0.6f), c + d * (cr * 0.92f) + Point<float> (0.5f, 0.6f) }, 0.5f);
    }

    void drawLabel (Graphics& g, Label& l) override
    {
        if (! l.isBeingEdited())
        {
            g.setColour (l.findColour (Label::textColourId));
            g.setFont (l.getFont());
            g.drawText (l.getText(), l.getLocalBounds().toFloat(), Justification::centred, false);
        }
    }

    Font getLabelFont (Label&) override { return ui::font (11.5f, 600); }
};

// Black recessed window with amber digits; click to type a value.
class Readout : public Label
{
public:
    explicit Readout (RangedAudioParameter& p) : param (p)
    {
        setEditable (true, false, false);
        setColour (Label::textColourId, Colour (0xffffb23e));
        setColour (TextEditor::textColourId, Colour (0xffffb23e));
        setColour (TextEditor::backgroundColourId, Colour (0xff0a0705));
        setColour (TextEditor::highlightColourId, Colour (0x55ffb23e));
        setColour (TextEditor::outlineColourId, Colours::transparentBlack);
        setColour (TextEditor::focusedOutlineColourId, Colours::transparentBlack);
        setFont (ui::font (11.5f, 600));
        setJustificationType (Justification::centred);
        onTextChange = [this]
        {
            const float v = param.getValueForText (getText());
            param.beginChangeGesture(); param.setValueNotifyingHost (v); param.endChangeGesture();
            refresh();
        };
        refresh();
    }
    void refresh()
    {
        if (! isBeingEdited())
            setText (param.getCurrentValueAsText(), dontSendNotification);
    }
    void paint (Graphics& g) override
    {
        auto r = getLocalBounds().toFloat();
        g.setColour (Colours::white.withAlpha (0.10f));
        g.fillRoundedRectangle (r.translated (0, 0.8f), 3.0f);
        ColourGradient bg (Colour (0xff050403), r.getX(), r.getY(), Colour (0xff1a1410), r.getX(), r.getBottom(), false);
        g.setGradientFill (bg);
        g.fillRoundedRectangle (r, 3.0f);
        g.setColour (Colours::black);
        g.drawRoundedRectangle (r.reduced (0.4f), 3.0f, 0.8f);
        Label::paint (g);
    }
private:
    RangedAudioParameter& param;
};

// =====================================================================================  buttons + LEDs
static void drawLed (Graphics& g, Point<float> c, float r, Colour col, bool on)
{
    g.setColour (Colours::black.withAlpha (0.8f));
    g.fillEllipse (Rectangle<float> (r * 2 + 2.4f, r * 2 + 2.4f).withCentre (c));
    if (on)
    {
        for (int i = 4; i >= 1; --i)
        {
            g.setColour (col.withAlpha (0.10f));
            g.fillEllipse (Rectangle<float> (r * 2 + (float) i * 2.6f, r * 2 + (float) i * 2.6f).withCentre (c));
        }
        ColourGradient lens (col.brighter (0.9f), c.x - r * 0.3f, c.y - r * 0.4f, col.darker (0.3f), c.x + r, c.y + r, true);
        g.setGradientFill (lens);
    }
    else
    {
        ColourGradient lens (col.darker (2.2f).withMultipliedSaturation (0.8f), c.x - r * 0.3f, c.y - r * 0.4f,
                             Colour (0xff0d0806), c.x + r, c.y + r, true);
        g.setGradientFill (lens);
    }
    g.fillEllipse (Rectangle<float> (r * 2, r * 2).withCentre (c));
    g.setColour (Colours::white.withAlpha (on ? 0.85f : 0.35f));
    g.fillEllipse (Rectangle<float> (r * 0.7f, r * 0.5f).withCentre (c.translated (-r * 0.3f, -r * 0.42f)));
}

class LedButton : public Button
{
public:
    LedButton (const String& name, Colour ledColour) : Button (name), led (ledColour)
    {
        setClickingTogglesState (true);
        setMouseCursor (MouseCursor::PointingHandCursor);
    }
    void paintButton (Graphics& g, bool over, bool down) override
    {
        auto r = getLocalBounds().toFloat().reduced (1.5f);
        // bezel ring
        g.setColour (Colours::black.withAlpha (0.65f));
        g.fillRoundedRectangle (r.expanded (1.2f).translated (0, 0.8f), 4.0f);
        auto cap = down ? r.reduced (0.8f).translated (0, 0.6f) : r;
        ColourGradient metal (Colour (0xfff1f2f3), cap.getX(), cap.getY(), Colour (0xff7e8287), cap.getX(), cap.getBottom(), false);
        metal.addColour (0.48, Colour (0xffcfd2d5));
        metal.addColour (0.52, Colour (0xffb3b7bb));
        if (down) metal.multiplyOpacity (0.92f);
        g.setGradientFill (metal);
        g.fillRoundedRectangle (cap, 3.5f);
        // fine brushing
        Random rr (42);
        for (float x = cap.getX() + 1; x < cap.getRight() - 1; x += 0.9f)
        {
            g.setColour ((rr.nextBool() ? Colours::white : Colours::black).withAlpha (0.05f));
            g.drawVerticalLine ((int) x, cap.getY() + 1, cap.getBottom() - 1);
        }
        g.setColour (Colours::white.withAlpha (over ? 0.75f : 0.55f));
        g.drawRoundedRectangle (cap.reduced (0.6f), 3.0f, 0.6f);
        g.setColour (Colours::black.withAlpha (0.6f));
        g.drawRoundedRectangle (cap, 3.5f, 0.8f);
        drawLed (g, cap.getCentre(), 3.6f, led, getToggleState());
    }
private:
    Colour led;
};

// =====================================================================================  VU meter
class VuMeterView : public Component, public SettableTooltipClient
{
public:
    std::function<void()> onClick;
    float reading = -40.0f;     // VU dB
    float refDbfs = -18.0f;

    VuMeterView() { setMouseCursor (MouseCursor::PointingHandCursor);
                    setTooltip ("Input VU. Click to change the reference level (0 VU = -20, -18 or -14 dBFS)."); }

    void mouseUp (const MouseEvent& e) override { if (e.mouseWasClicked() && onClick) onClick(); }

    // VU scale is linear in voltage
    static float scalePos (float db)
    {
        const float lo = std::pow (10.0f, -20.0f / 20.0f), hi = std::pow (10.0f, 3.0f / 20.0f);
        return (std::pow (10.0f, db / 20.0f) - lo) / (hi - lo);
    }

    void paint (Graphics& g) override
    {
        const auto b = getLocalBounds().toFloat();
        const float pi = MathConstants<float>::pi;

        // ---- bezel: black bakelite with a chrome lip
        g.setColour (Colours::black.withAlpha (0.5f));
        g.fillRoundedRectangle (b.translated (1.0f, 2.5f), 7.0f);
        ColourGradient bez (Colour (0xff2e2e30), b.getX(), b.getY(), Colour (0xff050505), b.getX(), b.getBottom(), false);
        g.setGradientFill (bez);
        g.fillRoundedRectangle (b, 7.0f);
        g.setColour (Colours::white.withAlpha (0.22f));
        g.drawRoundedRectangle (b.reduced (0.6f), 7.0f, 0.8f);

        auto window = b.reduced (9.0f, 9.0f);
        ColourGradient lip (Colour (0xffd8dbde), window.getX(), window.getY() - 2, Colour (0xff4a4d50), window.getX(), window.getBottom() + 2, false);
        g.setGradientFill (lip);
        g.fillRoundedRectangle (window.expanded (2.0f), 4.0f);

        // ---- backlit face
        ColourGradient face (Colour (0xfffff4d2), window.getCentreX(), window.getY() + window.getHeight() * 0.35f,
                             Colour (0xffdcb978), window.getX() - 10, window.getBottom(), true);
        g.setGradientFill (face);
        g.fillRoundedRectangle (window, 3.0f);

        Graphics::ScopedSaveState clip (g);
        g.reduceClipRegion (window.toNearestInt());

        const Point<float> pivot (window.getCentreX(), window.getBottom() + 40.0f);
        const float arcR = window.getHeight() * 0.98f;
        const float aMin = -0.72f, aMax = 0.72f;      // radians either side of vertical
        auto angleFor = [&] (float db) { return aMin + (aMax - aMin) * scalePos (db); };
        auto onArc = [&] (float a, float r) { return pivot + Point<float> (std::sin (a), -std::cos (a)) * r; };

        const Colour ink (0xff1c160e), red (0xffc4261a);

        // main arc
        Path black, redArc;
        black.addCentredArc (pivot.x, pivot.y, arcR, arcR, 0.0f, angleFor (-20.0f) - 0.02f, angleFor (0.0f), true);
        g.setColour (ink); g.strokePath (black, PathStrokeType (1.3f));
        redArc.addCentredArc (pivot.x, pivot.y, arcR + 2.2f, arcR + 2.2f, 0.0f, angleFor (0.0f), angleFor (3.0f) + 0.02f, true);
        g.setColour (red); g.strokePath (redArc, PathStrokeType (5.0f));

        // ticks + numbers
        struct Mark { float db; const char* txt; bool major; };
        const Mark marks[] = { { -20, "20", true }, { -15, "", false }, { -10, "10", true }, { -7, "7", true }, { -6, "", false },
                               { -5, "5", true }, { -4, "", false }, { -3, "3", true }, { -2, "2", true }, { -1, "1", true },
                               { -0.5f, "", false }, { 0, "0", true }, { 0.5f, "", false }, { 1, "1", true }, { 2, "2", true },
                               { 3, "3", true } };
        for (auto& m : marks)
        {
            const float a = angleFor (m.db);
            const Colour col = m.db > 0 ? red : ink;
            g.setColour (col);
            g.drawLine ({ onArc (a, arcR), onArc (a, arcR + (m.major ? 9.0f : 5.0f)) }, m.major ? 1.3f : 0.9f);
            if (*m.txt)
            {
                g.setFont (ui::font (exactlyEqual (m.db, 0.0f) ? 12.0f : 10.5f, 700));
                g.drawText (m.txt, Rectangle<float> (20, 12).withCentre (onArc (a, arcR + 17.0f)), Justification::centred, false);
            }
        }
        g.setFont (ui::font (13.0f, 700));
        g.setColour (ink);  g.drawText (CharPointer_UTF8 ("\xe2\x80\x93"), Rectangle<float> (14, 14).withCentre (onArc (aMin - 0.06f, arcR + 4.0f)), Justification::centred);
        g.setColour (red);  g.drawText ("+", Rectangle<float> (14, 14).withCentre (onArc (aMax + 0.06f, arcR + 4.0f)), Justification::centred);

        // percent scale under the arc
        g.setColour (ink.withAlpha (0.75f));
        g.setFont (ui::font (7.0f, 600));
        for (int pct : { 20, 40, 60, 80, 100 })
        {
            const float a = angleFor (20.0f * std::log10 ((float) pct / 100.0f));
            g.drawLine ({ onArc (a, arcR - 1.0f), onArc (a, arcR - 5.0f) }, 0.7f);
            g.drawText (String (pct), Rectangle<float> (18, 9).withCentre (onArc (a, arcR - 11.0f)), Justification::centred, false);
        }

        // legends
        g.setColour (ink);
        g.setFont (ui::font (20.0f, 700, 0.06f));
        g.drawText ("VU", Rectangle<float> (window.getX(), window.getY() + 79, window.getWidth(), 22), Justification::centred, false);
        g.setFont (ui::font (7.5f, 700, 0.25f));
        g.drawText ("INPUT", Rectangle<float> (window.getX(), window.getY() + 100, window.getWidth(), 9), Justification::centred, false);
        g.setFont (ui::font (6.8f, 600, 0.04f));
        g.setColour (ink.withAlpha (0.8f));
        const String refText = String (CharPointer_UTF8 ("0 VU = \xe2\x88\x92")) + String ((int) std::abs (refDbfs)) + " dBFS";
        g.drawText (refText, Rectangle<float> (window.getRight() - 70, window.getBottom() - 12, 66, 9), Justification::centredRight, false);

        // ---- needle
        const float shown = jlimit (-30.0f, 4.2f, reading);
        const float a = shown <= -30.0f ? angleFor (-60.0f) : angleFor (shown);
        const Point<float> tip = onArc (a, arcR + 8.0f), base = onArc (a, 20.0f);
        g.setColour (Colours::black.withAlpha (0.16f));
        g.drawLine ({ base.translated (2.5f, 3.0f), tip.translated (2.5f, 3.0f) }, 1.6f);
        g.setColour (Colour (0xff120e0a));
        g.drawLine ({ base, tip }, 1.4f);

        // pivot hood
        Path hood;
        const float hw = window.getWidth() * 0.15f;
        hood.addCentredArc (window.getCentreX(), window.getBottom() + 6.0f, hw, 20.0f, 0.0f, -pi * 0.5f, pi * 0.5f, true);
        hood.closeSubPath();
        ColourGradient hg (Colour (0xff3b3125), window.getCentreX(), window.getBottom() - 18, Colour (0xff0e0b08), window.getCentreX(), window.getBottom(), false);
        g.setGradientFill (hg);
        g.fillPath (hood);
        g.setColour (Colours::white.withAlpha (0.12f));
        g.strokePath (hood, PathStrokeType (0.7f));

        // inner shadow from the bezel, and the glass
        ColourGradient top (Colours::black.withAlpha (0.32f), window.getX(), window.getY(), Colours::transparentBlack, window.getX(), window.getY() + 14, false);
        g.setGradientFill (top); g.fillRect (window);
        ColourGradient side (Colours::black.withAlpha (0.18f), window.getX(), window.getY(), Colours::transparentBlack, window.getX() + 12, window.getY(), false);
        g.setGradientFill (side); g.fillRect (window);
        ColourGradient side2 (Colours::black.withAlpha (0.18f), window.getRight(), window.getY(), Colours::transparentBlack, window.getRight() - 12, window.getY(), false);
        g.setGradientFill (side2); g.fillRect (window);

        Path glare;
        glare.startNewSubPath (window.getX(), window.getY());
        glare.lineTo (window.getX() + window.getWidth() * 0.62f, window.getY());
        glare.lineTo (window.getX() + window.getWidth() * 0.30f, window.getBottom());
        glare.lineTo (window.getX(), window.getBottom());
        glare.closeSubPath();
        ColourGradient gl (Colours::white.withAlpha (0.20f), window.getX(), window.getY(), Colours::white.withAlpha (0.0f), window.getX() + 60, window.getY() + 90, false);
        g.setGradientFill (gl); g.fillPath (glare);
    }
};

class PeakLed : public Component
{
public:
    bool lit = false;
    ui::Palette pal = ui::palette (kDefaultFinish);
    void paint (Graphics& g) override
    {
        auto b = getLocalBounds().toFloat();
        drawLed (g, { b.getX() + 9.0f, b.getCentreY() }, 4.2f, Colour (0xffff2a1a), lit);
        ui::printText (g, "PEAK", b.withTrimmedLeft (22), ui::font (10.0f, 700, 0.18f), pal.ink, Justification::centredLeft, pal.enamel);
    }
};

// =====================================================================================  finish selector (bottom left)
class FinishSelector : public Component
{
public:
    std::function<void (Finish)> onPick;
    Finish current = kDefaultFinish;
    ui::Palette pal = ui::palette (kDefaultFinish);

    static constexpr float sw = 11.0f, gap = 4.0f;   // small circles

    Rectangle<float> swatch (int i) const { return { (float) i * (sw + gap) + 2.0f, (getHeight() - sw) * 0.5f, sw, sw }; }

    void paint (Graphics& g) override
    {
        for (int i = 0; i < kNumFinishes; ++i)
        {
            const auto r = swatch (i);
            const auto p = ui::palette ((Finish) i);
            g.setColour (Colours::black.withAlpha (0.45f));
            g.fillEllipse (r.translated (0.4f, 0.9f));
            ColourGradient fill (p.base.brighter (p.enamel ? 0.6f : 0.35f), r.getX() + r.getWidth() * 0.3f, r.getY() + r.getHeight() * 0.25f,
                                 p.base.darker (0.3f), r.getRight(), r.getBottom(), true);
            g.setGradientFill (fill);
            g.fillEllipse (r);
            if (p.enamel)   // a glossy pin-point highlight on the enamel swatches
            {
                g.setColour (Colours::white.withAlpha (0.6f));
                g.fillEllipse (Rectangle<float> (3.2f, 2.2f).withCentre (r.getCentre().translated (-2.0f, -2.6f)));
            }
            g.setColour (Colours::black.withAlpha (0.55f));
            g.drawEllipse (r, 0.7f);
            if ((int) current == i)
            {
                g.setColour (Colour (0xffffb000));
                g.drawEllipse (r.expanded (2.4f), 1.6f);
            }
        }
        const float textX = (float) kNumFinishes * (sw + gap) + 6.0f;
        ui::printText (g, String (finishShortName (current)).toUpperCase(), { textX, 0.0f, (float) getWidth() - textX, (float) getHeight() },
                       ui::font (8.5f, 700, 0.06f), pal.ink, Justification::centredLeft, pal.enamel);
    }

    void mouseUp (const MouseEvent& e) override
    {
        for (int i = 0; i < kNumFinishes; ++i)
            if (swatch (i).expanded (2.5f).contains (e.position) && onPick)
                onPick ((Finish) i);
    }
    void mouseMove (const MouseEvent& e) override
    {
        bool over = false;
        for (int i = 0; i < kNumFinishes; ++i) over |= swatch (i).expanded (2.5f).contains (e.position);
        setMouseCursor (over ? MouseCursor::PointingHandCursor : MouseCursor::NormalCursor);
    }
};

class HelpButton : public Button
{
public:
    ui::Palette pal = ui::palette (kDefaultFinish);
    HelpButton() : Button ("? Instructions") { setMouseCursor (MouseCursor::PointingHandCursor); setTooltip ("Instructions"); }
    void paintButton (Graphics& g, bool over, bool down) override
    {
        auto r = getLocalBounds().toFloat().reduced (1.0f);
        const float d = jmin (r.getWidth(), r.getHeight());
        auto c = Rectangle<float> (d, d).withCentre (r.getCentre()).translated (0, down ? 0.6f : 0.0f);
        g.setColour (Colours::black.withAlpha (0.5f));
        g.fillEllipse (c.translated (0.4f, 0.9f));
        ColourGradient metal (Colour (0xffeff0f1), c.getX(), c.getY(), Colour (0xff80848a), c.getX(), c.getBottom(), false);
        g.setGradientFill (metal);
        g.fillEllipse (c);
        g.setColour (Colours::black.withAlpha (0.55f));
        g.drawEllipse (c, 0.8f);
        g.setColour (Colour (over ? 0xff000000 : 0xff26292c));
        g.setFont (ui::font (13.0f, 700));
        g.drawText ("?", c, Justification::centred, false);
    }
};

// =====================================================================================  instructions overlay
class Instructions : public Component
{
public:
    Instructions()
    {
        text.setMultiLine (true);
        text.setReadOnly (true);
        text.setScrollbarsShown (true);
        text.setCaretVisible (false);
        text.setColour (TextEditor::backgroundColourId, Colours::transparentBlack);
        text.setColour (TextEditor::outlineColourId, Colours::transparentBlack);
        text.setColour (TextEditor::focusedOutlineColourId, Colours::transparentBlack);
        text.setColour (TextEditor::textColourId, Colour (0xffece6d8));
        text.setFont (ui::font (11.0f, 500));
        text.setText (body());
        addAndMakeVisible (text);
        close.onClick = [this] { setVisible (false); };
        close.setColour (TextButton::buttonColourId, Colour (0xff2a2622));
        close.setColour (TextButton::textColourOffId, Colour (0xffffb23e));
        addAndMakeVisible (close);
    }
    void paint (Graphics& g) override
    {
        auto r = getLocalBounds().toFloat();
        g.setColour (Colour (0xf20b0a09));
        g.fillRoundedRectangle (r, 6.0f);
        g.setColour (Colour (0xffffb23e).withAlpha (0.6f));
        g.drawRoundedRectangle (r.reduced (0.5f), 6.0f, 1.0f);
        g.setColour (Colour (0xffffb23e));
        g.setFont (ui::font (14.0f, 700, 0.1f));
        g.drawText ("HB500", r.removeFromTop (34).withTrimmedLeft (14), Justification::centredLeft, false);
    }
    void resized() override
    {
        auto r = getLocalBounds();
        close.setBounds (r.getRight() - 64, 7, 54, 20);
        text.setBounds (r.withTrimmedTop (34).reduced (8, 6));
    }
    static String body()
    {
        return String (CharPointer_UTF8 (
            "A 500-series style preamp module for your channel strip. Put it first on a track.\n\n"
            "INPUT VU\nShows the level coming into the plug-in, before GAIN, with real VU ballistics (300 ms). "
            "Aim for the needle to swing around 0 on the loud parts. Click the meter to change the reference: "
            "0 VU = \xe2\x88\x92" "20, \xe2\x88\x92" "18 (default) or \xe2\x88\x92" "14 dBFS.\n\n"
            "PEAK\nLights red when the gain stage is within 3 dB of its rails. A flicker on the loudest hits is "
            "the sweet spot for colour; solid red is heavy drive.\n\n"
            "GAIN  \xe2\x88\x92" "12 to +30 dB\nDrives the discrete gain stage and output transformer. Up to about +6 dB it's clean "
            "and punchy; past +12 it thickens and saturates; near the top it clips hard.\n\n"
            "TONE  Dark 5 \xe2\x80\x93 Bright 5\nA tilt around 800 Hz: turn right for more top and less bottom, left for the reverse. "
            "Centre is flat; double-click the knob to return to FLAT.\n\n"
            "OUTPUT  \xe2\x88\x92" "24 to +12 dB\nLevel out of the module. Pull it down as you push GAIN to keep the track level steady.\n\n"
            "\xc3\x98  Polarity flip.   IN  Switches the module in (green) or out, click-free.\n\n"
            "Knobs: drag up/down, double-click for default, click the number to type a value.\n"
            "FINISH: the round swatches at the bottom left (or right-click the faceplate).\n"
            "Resize from the bottom-right corner.\n\n"
            "Full details: HB500 User Guide.pdf, installed in Humble Bexar Audio."));
    }
private:
    TextEditor text;
    TextButton close { "Close" };
};

// =====================================================================================  the faceplate
class Faceplate : public Component, private AudioProcessorParameter::Listener
{
public:
    explicit Faceplate (HB500Processor& p) : proc (p)
    {
        setSize (HB500Editor::kBaseW, HB500Editor::kBaseH);

        auto knob = [this] (Slider& s, const char* id, double def, const String& tip)
        {
            s.setSliderStyle (Slider::RotaryVerticalDrag);
            s.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
            s.setRotaryParameters (geo::startAngle + MathConstants<float>::twoPi, geo::endAngle + MathConstants<float>::twoPi, true);
            s.setMouseDragSensitivity (220);
            s.setLookAndFeel (&look);
            s.setPopupMenuEnabled (false);
            s.setTooltip (tip);
            addAndMakeVisible (s);
            attachments.push_back (std::make_unique<AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, id, s));
            s.setDoubleClickReturnValue (true, def);
        };
        knob (gain, ids::gain, 0.0, "GAIN: drive into the gain stage");
        knob (tone, ids::tone, 0.0, "TONE: tilt EQ, dark to bright");
        knob (output, ids::output, 0.0, "OUTPUT: level out of the module");

        gain.setBounds   (Rectangle<int> (int (2 * geo::gainR + 12), int (2 * geo::gainR + 12)).withCentre ({ (int) geo::gainCx, (int) geo::gainCy }));
        tone.setBounds   (Rectangle<int> (int (2 * geo::toneR + 12), int (2 * geo::toneR + 12)).withCentre ({ (int) geo::toneCx, (int) geo::toneCy }));
        output.setBounds (Rectangle<int> (int (2 * geo::outR + 12),  int (2 * geo::outR + 12)).withCentre ({ (int) geo::outCx, (int) geo::outCy }));

        for (auto* r : { &gainRead, &toneRead, &outRead }) { r->setLookAndFeel (&look); addAndMakeVisible (*r); }
        gainRead.setBounds (geo::gainReadout);
        toneRead.setBounds (geo::toneReadout);
        outRead.setBounds (geo::outReadout);

        phaseBtn.setTooltip ("Polarity (phase) flip");
        inBtn.setTooltip ("IN: switch the module in or out");
        addAndMakeVisible (phaseBtn); addAndMakeVisible (inBtn);
        phaseBtn.setBounds (geo::phaseBtn); inBtn.setBounds (geo::inBtn);
        buttonAttachments.push_back (std::make_unique<AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, ids::phase, phaseBtn));
        buttonAttachments.push_back (std::make_unique<AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, ids::in, inBtn));

        vu.setBounds (geo::vu);
        vu.onClick = [this]
        {
            auto* prm = proc.apvts.getParameter (ids::vuRef);
            const int next = ((int) proc.apvts.getRawParameterValue (ids::vuRef)->load() + 1) % 3;
            prm->beginChangeGesture(); prm->setValueNotifyingHost (prm->convertTo0to1 ((float) next)); prm->endChangeGesture();
        };
        addAndMakeVisible (vu);

        peak.setBounds (geo::peak);
        peak.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (peak);

        finishSel.setBounds (geo::finish);
        finishSel.onPick = [this] (Finish f) { setFinish (f, true); };
        addAndMakeVisible (finishSel);

        help.setBounds (geo::help);
        help.onClick = [this] { instructions.setVisible (! instructions.isVisible()); instructions.toFront (false); };
        addAndMakeVisible (help);

        instructions.setBounds (geo::plate.toNearestInt().reduced (14, 40));
        addChildComponent (instructions);

        for (auto* id : { ids::gain, ids::tone, ids::output })
            proc.apvts.getParameter (id)->addListener (this);

        setFinish (proc.getFinish(), false);
    }

    ~Faceplate() override
    {
        for (auto* id : { ids::gain, ids::tone, ids::output })
            proc.apvts.getParameter (id)->removeListener (this);
        for (auto* s : { &gain, &tone, &output }) s->setLookAndFeel (nullptr);
        for (auto* r : { &gainRead, &toneRead, &outRead }) r->setLookAndFeel (nullptr);
    }

    void setFinish (Finish f, bool userChoice)
    {
        currentFinish = f;
        if (userChoice) proc.setFinish (f);
        pal = ui::palette (f);
        look.pal = pal; peak.pal = pal; finishSel.pal = pal; help.pal = pal;
        finishSel.current = f;
        plateImage = ui::makePlate (f, (int) (geo::plate.getWidth() * 2), (int) (geo::plate.getHeight() * 2));
        repaint();
    }

    // called by the editor at 60 Hz
    void tick()
    {
        const float r = proc.vuReading.load();
        const float ref = proc.getVuReferenceDbfs();
        if (std::abs (r - vu.reading) > 0.01f || ! exactlyEqual (ref, vu.refDbfs)) { vu.reading = r; vu.refDbfs = ref; vu.repaint(); }
        const bool pk = proc.peakLit.load();
        if (pk != peak.lit) { peak.lit = pk; peak.repaint(); }
        if (readoutsDirty.exchange (false)) { gainRead.refresh(); toneRead.refresh(); outRead.refresh(); }
    }

    // for the screenshot tool
    void setMeterForRender (float vuDb, bool pk) { vu.reading = vuDb; peak.lit = pk; repaint(); }
    void showInstructions (bool s) { instructions.setVisible (s); }

    void mouseUp (const MouseEvent& e) override
    {
        const bool logo = Rectangle<float> (60, 46, 180, 34).contains (e.position);
        if (e.mods.isPopupMenu() || (logo && e.mouseWasClicked()))
        {
            PopupMenu m;
            m.addSectionHeader ("Faceplate finish");
            for (int i = 0; i < kNumFinishes; ++i)
                m.addItem (i + 1, finishName ((Finish) i), true, (int) currentFinish == i);
            m.addSeparator();
            m.addItem (100, "Instructions");
            m.showMenuAsync (PopupMenu::Options().withTargetScreenArea (Rectangle<int> (e.getScreenX(), e.getScreenY(), 1, 1)),
                             [safe = SafePointer<Faceplate> (this)] (int res)
                             {
                                 if (safe == nullptr || res == 0) return;
                                 if (res == 100) { safe->instructions.setVisible (true); safe->instructions.toFront (false); }
                                 else safe->setFinish ((Finish) (res - 1), true);
                             });
        }
    }

    void paint (Graphics& g) override
    {
        paintRack (g);

        const auto P = geo::plate;
        g.setOpacity (1.0f);   // drawImage uses the current colour's alpha; the rack shadow left it at 0.5
        g.drawImage (plateImage, P, RectanglePlacement::stretchToFit);

        // plate bevel
        g.setColour (Colours::white.withAlpha (pal.enamel ? 0.22f : 0.35f));
        g.drawLine (P.getX() + 2, P.getY() + 0.5f, P.getRight() - 2, P.getY() + 0.5f, 1.0f);
        g.drawLine (P.getX() + 0.5f, P.getY() + 2, P.getX() + 0.5f, P.getBottom() - 2, 0.8f);
        g.setColour (Colours::black.withAlpha (0.55f));
        g.drawLine (P.getX() + 2, P.getBottom() - 0.5f, P.getRight() - 2, P.getBottom() - 0.5f, 1.0f);
        g.drawLine (P.getRight() - 0.5f, P.getY() + 2, P.getRight() - 0.5f, P.getBottom() - 2, 0.8f);

        const bool en = pal.enamel;

        // ---- header
        {
            // [bear] HUMBLE BEXAR AUDIO: cream-outline bear on Gunmetal Blue and Polished Enamel Black
            const auto brandFont = ui::font (10.5f, 700, 0.22f);
            const bool darkFinish = currentFinish == Finish::gunmetalBlue || currentFinish == Finish::enamelBlack;
            const auto textArea = bexar::drawBearBeforeLabel (g, "HUMBLE BEXAR AUDIO", brandFont, { P.getX(), 32, P.getWidth(), 13 },
                                                              Justification::centred, darkFinish);
            ui::printText (g, "HUMBLE BEXAR AUDIO", textArea, brandFont, pal.ink, Justification::centred, en);
        }
        ui::printText (g, "HB500", { P.getX(), 48, P.getWidth(), 30 }, ui::font (28.0f, 700, 0.16f), pal.ink, Justification::centred, en);
        ui::printText (g, "500 SERIES PREAMPLIFIER", { P.getX(), 79, P.getWidth(), 11 }, ui::font (8.5f, 600, 0.20f), pal.inkSoft, Justification::centred, en);
        g.setColour (pal.accent);
        g.fillRect (Rectangle<float> (118, 93, 64, 1.6f));

        // ---- GAIN scale
        const Point<float> gc (geo::gainCx, geo::gainCy);
        ui::printText (g, "GAIN", { P.getX(), 289, P.getWidth(), 13 }, ui::font (11.5f, 700, 0.22f), pal.ink, Justification::centred, en);
        ui::drawScale (g, gc, geo::gainR + 7, geo::gainR + 15, 15, 2, pal, 1.4f);          // every 3 dB, majors every 6
        const char* gainLabels[] = { "-12", "-6", "0", "+6", "+12", "+18", "+24", "+30" };
        for (int i = 0; i < 8; ++i)
            ui::drawScaleLabel (g, gc, geo::gainR + 26, (float) i / 7.0f, gainLabels[i], ui::font (10.0f, 600), pal.ink);
        ui::printText (g, "dB", { geo::gainCx - 20, geo::gainCy + 50, 40, 10 }, ui::font (8.0f, 600, 0.1f), pal.inkSoft, Justification::centred, en);

        // ---- TONE scale
        const Point<float> tc (geo::toneCx, geo::toneCy);
        ui::printText (g, "TONE", { P.getX(), 469, P.getWidth(), 13 }, ui::font (11.5f, 700, 0.22f), pal.ink, Justification::centred, en);
        ui::drawScale (g, tc, geo::toneR + 6, geo::toneR + 12, 11, 5, pal, 1.3f);
        ui::printText (g, "DARK", { 40, geo::toneCy - 7, 58, 14 }, ui::font (9.5f, 700, 0.18f), pal.ink, Justification::centredRight, en);
        ui::printText (g, "BRIGHT", { 202, geo::toneCy - 7, 66, 14 }, ui::font (9.5f, 700, 0.18f), pal.ink, Justification::centredLeft, en);

        // ---- OUTPUT scale
        const Point<float> oc (geo::outCx, geo::outCy);
        ui::printText (g, "OUTPUT", { P.getX(), 595, P.getWidth(), 13 }, ui::font (10.5f, 700, 0.22f), pal.ink, Justification::centred, en);
        ui::drawScale (g, oc, geo::outR + 5, geo::outR + 10, 13, 4, pal, 1.2f);            // every 3 dB, majors every 12
        ui::drawScaleLabel (g, oc, geo::outR + 22, 0.0f, "-24", ui::font (8.5f, 600), pal.ink);
        ui::drawScaleLabel (g, oc, geo::outR + 18, 24.0f / 36.0f, "0", ui::font (8.5f, 600), pal.ink);
        ui::drawScaleLabel (g, oc, geo::outR + 22, 1.0f, "+12", ui::font (8.5f, 600), pal.ink);

        // ---- switch legends
        ui::printText (g, CharPointer_UTF8 ("\xc3\x98"), { (float) geo::phaseBtn.getX(), 711, (float) geo::phaseBtn.getWidth(), 14 },
                       ui::font (12.0f, 700), pal.ink, Justification::centred, en);
        ui::printText (g, "IN", { (float) geo::inBtn.getX(), 711, (float) geo::inBtn.getWidth(), 14 },
                       ui::font (11.0f, 700, 0.18f), pal.ink, Justification::centred, en);

        // divider above the finish row
        g.setColour (pal.inkSoft.withAlpha (0.45f));
        g.fillRect (Rectangle<float> (28, 764, 236, 0.8f));

        // ---- screws (slightly different turn on each, like real ones)
        const float turns[4] = { 0.35f, 1.1f, 0.8f, 0.15f };
        for (int i = 0; i < 4; ++i)
            ui::drawScrew (g, geo::screws[i], geo::screwR, turns[i], pal);
    }

private:
    // the rack slot: anodised rails and the edges of the neighbouring modules
    void paintRack (Graphics& g)
    {
        g.fillAll (Colour (0xff0a0a0a));
        // rails behind the module ears
        for (float y : { 0.0f, geo::H - 40.0f })
        {
            ColourGradient rail (Colour (0xff4b4d50), 0, y, Colour (0xff1d1e20), 0, y + 40, false);
            g.setGradientFill (rail);
            g.fillRect (0.0f, y, geo::W, 40.0f);
        }
        // neighbouring modules (left: dark grey enamel, right: brushed silver)
        auto neighbour = [&] (Rectangle<float> r, Colour hi, Colour lo, bool screwOnLeft)
        {
            ColourGradient gr (hi, r.getX(), r.getY(), lo, r.getRight(), r.getY(), false);
            g.setGradientFill (gr);
            g.fillRect (r);
            ColourGradient shade (Colours::white.withAlpha (0.10f), 0, r.getY(), Colours::black.withAlpha (0.25f), 0, r.getBottom(), false);
            g.setGradientFill (shade);
            g.fillRect (r);
            ui::Palette sp = ui::palette (Finish::silver);
            for (float y : { 22.0f, 818.0f })
            {
                Graphics::ScopedSaveState s (g);
                g.reduceClipRegion (r.toNearestInt());
                ui::drawScrew (g, { screwOnLeft ? r.getX() + 1.0f : r.getRight() - 1.0f, y }, geo::screwR, 0.6f, sp);
            }
        };
        neighbour ({ 0, 6, 8.5f, 828 }, Colour (0xff2a2b2d), Colour (0xff161718), false);
        neighbour ({ 291.5f, 6, 8.5f, 828 }, Colour (0xffb9bcc0), Colour (0xff8e9196), true);
        // slot gaps
        g.setColour (Colours::black);
        g.fillRect (8.5f, 0.0f, 3.5f, geo::H);
        g.fillRect (288.0f, 0.0f, 3.5f, geo::H);
        // drop shadow of our module onto the rack
        g.setColour (Colours::black.withAlpha (0.5f));
        g.fillRoundedRectangle (geo::plate.translated (0.0f, 1.5f).expanded (0.8f), 2.0f);
    }

    void parameterValueChanged (int, float) override { readoutsDirty = true; }
    void parameterGestureChanged (int, bool) override {}

    HB500Processor& proc;
    KnobLook look;
    ui::Palette pal = ui::palette (kDefaultFinish);
    Finish currentFinish = kDefaultFinish;
    Image plateImage;

    Slider gain, tone, output;
    Readout gainRead { *proc.apvts.getParameter (ids::gain) };
    Readout toneRead { *proc.apvts.getParameter (ids::tone) };
    Readout outRead  { *proc.apvts.getParameter (ids::output) };
    LedButton phaseBtn { "Polarity", Colour (0xffffa21f) };
    LedButton inBtn    { "In", Colour (0xff3cff5a) };
    VuMeterView vu;
    PeakLed peak;
    FinishSelector finishSel;
    HelpButton help;
    Instructions instructions;
    std::atomic<bool> readoutsDirty { true };

    std::vector<std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment>> attachments;
    std::vector<std::unique_ptr<AudioProcessorValueTreeState::ButtonAttachment>> buttonAttachments;
};

// =====================================================================================  editor
HB500Editor::HB500Editor (HB500Processor& p)
    : AudioProcessorEditor (p), processor (p)
{
    content = std::make_unique<Faceplate> (p);
    addAndMakeVisible (*content);

    setResizable (true, true);
    getConstrainer()->setFixedAspectRatio ((double) kBaseW / (double) kBaseH);
    setResizeLimits (kBaseW / 2, kBaseH / 2, kBaseW * 3 / 2, kBaseH * 3 / 2);
    setSize (kBaseW * 9 / 10, kBaseH * 9 / 10);
    startTimerHz (60);
}

HB500Editor::~HB500Editor() { stopTimer(); }

void HB500Editor::resized()
{
    const float s = (float) getWidth() / (float) kBaseW;
    content->setTransform (AffineTransform::scale (s));
    content->setBounds (0, 0, kBaseW, kBaseH);
}

void HB500Editor::timerCallback() { content->tick(); }

void HB500Editor::prepareForRender (Finish f, float vuDb, bool peakLit, bool showInstructions)
{
    stopTimer();
    content->tick();
    content->setFinish (f, false);
    content->setMeterForRender (vuDb, peakLit);
    content->showInstructions (showInstructions);
}
