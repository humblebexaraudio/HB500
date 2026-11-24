#!/usr/bin/env python3
"""Builds docs/HB500 User Guide.pdf (Frazzler user-guide template).

    pip install reportlab
    python3 docs/make_user_guide.py

Screenshots come from docs/images (rendered from the real faceplate code by tools/render_faceplate.cpp).
If Resources/badge.png (the Humble Bexar circle badge) exists, it is placed on the cover.
"""
import os
from reportlab.lib.pagesizes import letter
from reportlab.lib.units import inch
from reportlab.lib import colors
from reportlab.lib.styles import ParagraphStyle
from reportlab.lib.enums import TA_CENTER, TA_LEFT
from reportlab.platypus import (BaseDocTemplate, PageTemplate, Frame, Paragraph, Spacer, Image, Table,
                                TableStyle, PageBreak, KeepTogether, NextPageTemplate, Flowable)
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
IMG = os.path.join(HERE, "images")

# Humble Bexar bear head icon, centred at the top of the cover page (Humble-Bexar-Logo-Options.md)
BEAR_ICON = os.path.join(os.path.dirname(HERE), "Resources", "logo", "humble-bexar-bear-head-icon.png")
OUT = os.path.join(HERE, "HB500 User Guide.pdf")
FONTS = os.path.join(ROOT, "Resources", "fonts")
VERSION = "1.1.0"

pdfmetrics.registerFont(TTFont("Fira", os.path.join(FONTS, "FiraSans-Medium.ttf")))
pdfmetrics.registerFont(TTFont("Fira-Semi", os.path.join(FONTS, "FiraSans-SemiBold.ttf")))
pdfmetrics.registerFont(TTFont("Fira-Bold", os.path.join(FONTS, "FiraSans-Bold.ttf")))
pdfmetrics.registerFontFamily("Fira", normal="Fira", bold="Fira-Bold", italic="Fira", boldItalic="Fira-Bold")

INK = colors.HexColor("#1b1b1d")
SOFT = colors.HexColor("#55534f")
ACCENT = colors.HexColor("#c8382b")
AMBER = colors.HexColor("#d98a12")
RULE = colors.HexColor("#d9d5cc")
PANEL = colors.HexColor("#f4f1ea")

S = {
    "body": ParagraphStyle("body", fontName="Fira", fontSize=10, leading=14.5, textColor=INK, spaceAfter=7),
    "h1": ParagraphStyle("h1", fontName="Fira-Bold", fontSize=20, leading=24, textColor=INK, spaceBefore=4, spaceAfter=10),
    "h2": ParagraphStyle("h2", fontName="Fira-Bold", fontSize=13, leading=17, textColor=ACCENT, spaceBefore=10, spaceAfter=5),
    "small": ParagraphStyle("small", fontName="Fira", fontSize=8.5, leading=11.5, textColor=SOFT),
    "cell": ParagraphStyle("cell", fontName="Fira", fontSize=9, leading=12, textColor=INK),
    "cellb": ParagraphStyle("cellb", fontName="Fira-Bold", fontSize=9, leading=12, textColor=INK),
    "head": ParagraphStyle("head", fontName="Fira-Bold", fontSize=9, leading=12, textColor=colors.white),
    "bullet": ParagraphStyle("bullet", fontName="Fira", fontSize=10, leading=14.5, textColor=INK, leftIndent=14,
                             bulletIndent=2, spaceAfter=3.5),
    "caption": ParagraphStyle("caption", fontName="Fira", fontSize=8.5, leading=11, textColor=SOFT, alignment=TA_CENTER),
    "tip": ParagraphStyle("tip", fontName="Fira", fontSize=9.5, leading=13.5, textColor=INK),
}

def P(text, style="body"): return Paragraph(text, S[style])
def B(text): return Paragraph(text, S["bullet"], bulletText="\u2022")
def N(n, text): return Paragraph(text, S["bullet"], bulletText=f"{n}.")

def table(rows, widths, header=True):
    data = [[Paragraph(c, S["head"] if (header and i == 0) else (S["cellb"] if j == 0 else S["cell"]))
             for j, c in enumerate(r)] for i, r in enumerate(rows)]
    t = Table(data, colWidths=widths, repeatRows=1 if header else 0)
    style = [("VALIGN", (0, 0), (-1, -1), "TOP"),
             ("LINEBELOW", (0, 0), (-1, -1), 0.5, RULE),
             ("TOPPADDING", (0, 0), (-1, -1), 3.5), ("BOTTOMPADDING", (0, 0), (-1, -1), 3.5),
             ("LEFTPADDING", (0, 0), (-1, -1), 6), ("RIGHTPADDING", (0, 0), (-1, -1), 6)]
    if header:
        style += [("BACKGROUND", (0, 0), (-1, 0), INK)]
    for i in range(1 if header else 0, len(rows)):
        if i % 2 == 0:
            style.append(("BACKGROUND", (0, i), (-1, i), PANEL))
    t.setStyle(TableStyle(style))
    return t

def tip(text, label="TIP"):
    t = Table([[Paragraph(f"<font name='Fira-Bold' color='#c8382b'>{label}</font>&nbsp;&nbsp;{text}", S["tip"])]],
              colWidths=[6.5 * inch])
    t.setStyle(TableStyle([("BACKGROUND", (0, 0), (-1, -1), PANEL), ("LINEBEFORE", (0, 0), (0, -1), 3, ACCENT),
                           ("LEFTPADDING", (0, 0), (-1, -1), 10), ("TOPPADDING", (0, 0), (-1, -1), 7),
                           ("BOTTOMPADDING", (0, 0), (-1, -1), 7)]))
    return KeepTogether([Spacer(1, 4), t, Spacer(1, 8)])

def img(name, width):
    path = os.path.join(IMG, name)
    from reportlab.lib.utils import ImageReader
    w, h = ImageReader(path).getSize()
    return Image(path, width=width, height=width * h / w)

class Rule(Flowable):
    def __init__(self, width=6.5 * inch, color=ACCENT, thick=2):
        super().__init__(); self.width, self.color, self.thick = width, color, thick
    def wrap(self, *a): return self.width, self.thick + 6
    def draw(self):
        self.canv.setStrokeColor(self.color); self.canv.setLineWidth(self.thick)
        self.canv.line(0, 3, self.width, 3)

# ------------------------------------------------------------------ page decoration
def cover_page(c, doc):
    W, H = letter
    c.saveState()
    c.setFillColor(colors.HexColor("#0d0d0f")); c.rect(0, 0, W, H, stroke=0, fill=1)
    # glossy diagonal sheen like the enamel faceplate
    c.setFillColor(colors.Color(1, 1, 1, alpha=0.045))
    p = c.beginPath(); p.moveTo(0, H * 0.62); p.lineTo(W, H * 0.92); p.lineTo(W, H * 1.0); p.lineTo(0, H * 0.70); p.close()
    c.drawPath(p, stroke=0, fill=1)
    c.setFillColor(colors.HexColor("#efe8d8"))
    c.setFont("Fira-Bold", 11); c.drawString(0.8 * inch, H - 1.9 * inch, "HUMBLE BEXAR AUDIO")
    c.setFont("Fira-Bold", 46); c.drawString(0.8 * inch, H - 2.75 * inch, "HB500")
    c.setFillColor(colors.HexColor("#b9b2a4"))
    c.setFont("Fira-Semi", 15); c.drawString(0.82 * inch, H - 3.15 * inch, "500-series style preamp")
    c.setFont("Fira-Semi", 12); c.drawString(0.82 * inch, H - 3.62 * inch, "User Guide")
    c.setStrokeColor(ACCENT); c.setLineWidth(3); c.line(0.82 * inch, H - 3.34 * inch, 2.4 * inch, H - 3.34 * inch)
    c.setFont("Fira", 10.5); c.setFillColor(colors.HexColor("#b9b2a4"))
    lines = ["Gain, tone and an input VU meter,",
             "in a module built for your channel strip.",
             "",
             "AU  \u00b7  VST3  \u00b7  AUv3",
             "macOS 10.13 or later  \u00b7  Windows 10/11  \u00b7  iPhone & iPad",
             "", f"Version {VERSION}"]
    y = H - 4.1 * inch
    for ln in lines:
        c.drawString(0.82 * inch, y, ln); y -= 15
    badge = os.path.join(ROOT, "Resources", "badge.png")
    if os.path.exists(badge):
        c.drawImage(badge, 0.8 * inch, 0.8 * inch, 1.3 * inch, 1.3 * inch, mask="auto")
    # faceplate
    from reportlab.lib.utils import ImageReader
    ir = ImageReader(os.path.join(IMG, "enamel-black.png")); iw, ih = ir.getSize()
    h = H - 2.75 * inch; w = h * iw / ih
    c.drawImage(ir, W - w - 0.8 * inch, 1.1 * inch, w, h)
    icon = 1.0 * inch
    c.drawImage(BEAR_ICON, (W - icon) / 2, H - 0.3 * inch - icon, icon, icon, mask="auto")
    c.restoreState()

def body_page(c, doc):
    W, H = letter
    c.saveState()
    c.setStrokeColor(RULE); c.setLineWidth(0.6)
    c.line(inch, H - 0.62 * inch, W - inch, H - 0.62 * inch)
    c.setFont("Fira-Bold", 8); c.setFillColor(SOFT)
    c.drawString(inch, H - 0.55 * inch, "HB500  \u00b7  USER GUIDE")
    c.drawRightString(W - inch, H - 0.55 * inch, "HUMBLE BEXAR AUDIO")
    c.line(inch, 0.62 * inch, W - inch, 0.62 * inch)
    c.setFont("Fira", 8)
    c.drawString(inch, 0.45 * inch, f"Version {VERSION}")
    c.drawRightString(W - inch, 0.45 * inch, str(doc.page))
    c.restoreState()

# ------------------------------------------------------------------ content
def build():
    doc = BaseDocTemplate(OUT, pagesize=letter, title="HB500 User Guide", author="Humble Bexar Audio",
                          subject="500-series style preamp plug-in", leftMargin=inch, rightMargin=inch,
                          topMargin=0.9 * inch, bottomMargin=0.85 * inch)
    frame = Frame(doc.leftMargin, doc.bottomMargin, doc.width, doc.height, id="f")
    doc.addPageTemplates([PageTemplate("cover", frames=[frame], onPage=cover_page),
                          PageTemplate("body", frames=[frame], onPage=body_page)])
    st = [NextPageTemplate("body"), PageBreak()]

    # ---- 1 Welcome
    st += [P("Welcome", "h1"), Rule(), Spacer(1, 6),
           P("HB500 is a preamp module in the 500-series tradition: one narrow, tall faceplate that sits at the top "
             "of a channel strip and sets the sound of everything after it. Turn <b>GAIN</b> up and the signal pushes a "
             "discrete gain stage and an output transformer: clean and punchy at first, then thicker, then saturated, "
             "then clipping. <b>TONE</b> tilts the sound darker or brighter around 800 Hz. <b>OUTPUT</b> sets the level "
             "that leaves the module. An analog <b>VU meter</b> shows the level coming in, so you can set up every "
             "track the way an engineer sets up a console."),
           P("The faceplate is polished black enamel by default. You can switch to polished cream enamel or one of six brushed-metal finishes. It is drawn live, "
             "so it stays sharp at any size."),
           P("What's in this guide", "h2"),
           table([["Section", "What it covers"],
                  ["Installing", "macOS, Windows, iPhone and iPad, and finding HB500 in your DAW"],
                  ["Quick start", "Five steps from an empty insert to a good sound"],
                  ["The controls", "Every knob, switch, meter and light"],
                  ["The input VU meter", "Reading it, and choosing a reference level"],
                  ["Faceplate finishes", "The eight finishes and how to switch"],
                  ["Starting settings", "Settings for vocals, drums, bass, guitars and buses"],
                  ["Troubleshooting", "Common problems and fixes"],
                  ["Uninstalling", "Removing it from each system"],
                  ["Specifications", "Formats, ranges, processing details"]],
                 [1.7 * inch, 4.8 * inch]),
           PageBreak()]

    # ---- 2 Installing
    st += [P("Installing", "h1"), Rule(), Spacer(1, 6),
           P("macOS", "h2"),
           P("Requires macOS 10.13 High Sierra or later, so it runs on older Intel Macs as well as current ones. It runs natively on Apple Silicon and Intel Macs."),
           N(1, "Double-click <b>HB500-1.1.0-macOS.pkg</b>."),
           N(2, "If macOS says it can't check the installer, open <b>System Settings \u2192 Privacy &amp; Security</b> "
                "(on macOS 12 and earlier: <b>System Preferences \u2192 Security &amp; Privacy</b>) and click <b>Open Anyway</b>. "
                "You can also Control-click the file and choose <b>Open</b>."),
           N(3, "Follow the steps. <b>Customize</b> on the Installation Type page lets you choose the Audio Unit, the VST3 and the guide."),
           N(4, "Restart your DAW."),
           Spacer(1, 4),
           table([["Item", "Installed to"],
                  ["Audio Unit", "/Library/Audio/Plug-Ins/Components/HB500.component"],
                  ["VST3", "/Library/Audio/Plug-Ins/VST3/HB500.vst3"],
                  ["User guide", "/Applications/Humble Bexar Audio/HB500 User Guide.pdf"]],
                 [1.4 * inch, 5.1 * inch]),
           P("Windows", "h2"),
           P("Requires 64-bit Windows 10 or 11 and a VST3 host."),
           N(1, "Double-click <b>HB500-1.1.0-Windows-Setup.exe</b>. If SmartScreen appears, click <b>More info \u2192 Run anyway</b>."),
           N(2, "Choose the parts to install: the VST3 plug-in (always), the standalone app and the user guide."),
           N(3, "Restart your DAW or run its plug-in rescan."),
           Spacer(1, 4),
           table([["Item", "Installed to"],
                  ["VST3", "C:\\Program Files\\Common Files\\VST3\\HB500.vst3"],
                  ["Standalone, guide", "C:\\Program Files\\Humble Bexar Audio\\HB500\\ (plus Start menu shortcuts)"]],
                 [1.4 * inch, 5.1 * inch]),
           P("iPhone and iPad", "h2"),
           P("HB500 runs as an AUv3 effect on iOS and iPadOS. Install the app from TestFlight or the App Store "
             "(or from Xcode if you build it yourself), open it once, then add it as an effect in GarageBand, Logic Pro "
             "for iPad, AUM, Cubasis or any AUv3 host under <b>Audio Units \u2192 Humble Bexar Audio \u2192 HB500</b>."),
           KeepTogether([P("Finding it in your DAW", "h2"),
           table([["DAW", "Where to look", "DAW", "Where to look"],
                  ["Logic Pro", "Audio FX \u2192 Audio Units \u2192 Humble Bexar Audio", "Reaper", "FX browser \u2192 VST3 or AU"],
                  ["Ableton Live", "Plug-ins \u2192 Audio Units or VST3", "Studio One", "Effects \u2192 Humble Bexar Audio"],
                  ["Cubase / Nuendo", "Insert \u2192 Humble Bexar Audio", "FL Studio", "Mixer insert, after Find plugins"],
                  ["GarageBand", "Plug-ins \u2192 Audio Units", "Pro Tools", "Not supported (needs AAX)"]],
                 [1.05 * inch, 2.2 * inch, 0.95 * inch, 2.3 * inch])]),
           Spacer(1, 14)]

    # ---- 3 Quick start
    qs = S["bullet"]
    steps = [N(1, "Insert HB500 in the <b>first slot</b> of a track, before EQ and compression, like the preamp at the top of a channel strip."),
             N(2, "Play the loudest part. Watch the <b>VU</b>: the needle should swing around <b>0</b>. If it hardly moves, "
                  "or slams into the red, click the meter to change the reference, or adjust the clip gain or track level feeding it."),
             N(3, "Raise <b>GAIN</b> until the sound thickens the way you like. When the <b>PEAK</b> light starts to flicker on the "
                  "loudest notes, the gain stage is working hard; that's often the sweet spot."),
             N(4, "Pull <b>OUTPUT</b> down by about the same amount you turned GAIN up, so the track sits at the same level. "
                  "Then switch <b>IN</b> off and on to compare honestly."),
             N(5, "Shape the colour with <b>TONE</b>: right for more air and less weight, left for warmth.")]
    shots = [Table([[img("enamel-black.png", 0.92 * inch), img("driven.png", 0.92 * inch)]], colWidths=[1.05 * inch, 1.05 * inch]),
             P("Left: everyday (GAIN +9, OUTPUT \u22124). Right: driven hard (GAIN +21, OUTPUT \u221214, polarity flipped); "
               "PEAK is lit.", "caption")]
    st += [P("Quick start", "h1"), Rule(), Spacer(1, 6),
           Table([[steps, shots]], colWidths=[4.3 * inch, 2.2 * inch],
                 style=[("VALIGN", (0, 0), (-1, -1), "TOP"), ("LEFTPADDING", (0, 0), (-1, -1), 0)]),
           tip("A good rule of thumb: GAIN +x dB, OUTPUT \u2212x dB. You hear the character, not just \"louder\", "
               "and the plug-ins after it see the same level."),
           PageBreak()]

    # ---- 4 Controls
    st += [P("The controls", "h1"), Rule(), Spacer(1, 6),
           Table([[img("enamel-black.png", 2.15 * inch),
                   [P("From top to bottom, the module carries:"),
                    B("<b>HUMBLE BEXAR AUDIO</b> and the <b>HB500</b> nameplate"),
                    B("the <b>input VU meter</b> and the <b>PEAK</b> light"),
                    B("<b>GAIN</b>, the large knob"),
                    B("<b>TONE</b>, between DARK and BRIGHT"),
                    B("<b>OUTPUT</b>, the small knob"),
                    B("the <b>\u00d8</b> (polarity) and <b>IN</b> push buttons, each with an LED"),
                    B("the small round <b>finish swatches</b> (bottom left) and the <b>?</b> instructions button (bottom right)"),
                    Spacer(1, 6),
                    P("Amber readouts under each knob show the exact value. <b>Drag</b> a knob up or down to turn it, "
                      "<b>double-click</b> to return it to its default, and <b>click the readout</b> to type a value."),
                    P("The module sits in a rack slot between two neighbouring modules, the way it would in a 500-series "
                      "rack. Drag the window's bottom-right corner to resize it from 50 % to 150 %.")]]],
                 colWidths=[2.5 * inch, 4.0 * inch], style=[("VALIGN", (0, 0), (-1, -1), "TOP")]),
           Spacer(1, 10),
           table([["Control", "Range", "What it does"],
                  ["GAIN", "\u221212 to +30 dB", "How hard the signal drives the gain stage and transformer. 0 dB is unity. "
                   "Up to about +6 dB it's clean; past +12 it thickens and saturates; near +30 it clips hard."],
                  ["TONE", "Dark 5 \u2013 Bright 5 dB", "A tilt EQ pivoting at 800 Hz. At Bright 5, the top end rises about 5 dB "
                   "and the low end falls about 5 dB; Dark does the reverse. Centre (Flat) is no change."],
                  ["OUTPUT", "\u221224 to +12 dB", "Level leaving the module. Use it to match the level after adding GAIN."],
                  ["\u00d8", "on / off", "Flips the polarity (phase). Amber LED when flipped. Use it to line up a second mic, "
                   "or the top and bottom mics on a snare."],
                  ["IN", "on / off", "Switches the module in (green LED) or out. Out passes the audio through untouched, "
                   "with the same latency, and switching is click-free."],
                  ["VU meter", "\u221220 to +3 VU", "The level coming into the plug-in, before GAIN. Click it to change the reference "
                   "(see the next section)."],
                  ["PEAK", "light", "Lights red when the gain stage comes within 3 dB of its limit, and holds for a quarter "
                   "second so you can see short peaks."],
                  ["FINISH", "8 round swatches", "Bottom left. Changes the look of the faceplate only."],
                  ["?", "button", "Opens short instructions on the faceplate. Click <b>Close</b> to hide them."]],
                 [0.95 * inch, 1.35 * inch, 4.2 * inch])]

    # ---- 5 VU
    st += [Spacer(1, 14), P("The input VU meter", "h1"), Rule(), Spacer(1, 6),
           P("A VU meter shows average level the way your ears hear loudness, not the instant peaks a digital meter shows. "
             "HB500's needle has standard VU ballistics: it takes about 300 ms to reach a new level and overshoots "
             "it by about 1 %, so it moves smoothly and settles the way a hardware meter does."),
           P("It measures the signal <b>arriving at the plug-in</b>, before GAIN. That makes it a gain-staging tool: set the "
             "level going into HB500 so the needle swings around 0, and you know every track starts from the same "
             "place, whatever you do with GAIN afterwards."),
           P("Choosing the reference", "h2"),
           P("0 VU corresponds to a digital level. Click anywhere on the meter to step through three references; the "
             "current one is printed at the bottom right of the meter face."),
           table([["Reference", "Use it for"],
                  ["0 VU = \u221218 dBFS (default)", "Most recording and mixing. The usual match for analog +4 dBu gear."],
                  ["0 VU = \u221220 dBFS", "More headroom: dynamic sources, orchestral and acoustic material, or film work."],
                  ["0 VU = \u221214 dBFS", "Hot, dense material, such as modern pop or EDM stems that would pin the needle at \u221218."]],
                 [2.1 * inch, 4.4 * inch]),
           tip("The needle reads average level, so drums will peak much higher than the VU shows. Watch the PEAK light "
               "for the gain stage, and your DAW's meters for clipping at the output.", "NOTE"),
           KeepTogether([P("PEAK and headroom", "h2"),
           P("Inside the module, the gain stage clips about 20 dB above 0 VU (at the default reference), like a hardware "
             "preamp running from \u00b116 V rails. PEAK warns you 3 dB before that point. Brief flickers add bite; a "
             "solid red light means heavy saturation, which is fine when that's the sound you want.")]),
           PageBreak()]

    # ---- 6 Finishes
    finishes = [("silver.png", "Silver"), ("gunmetal-blue.png", "Gunmetal Blue"), ("burnt-orange.png", "Burnt Orange"),
                ("vintage.png", "Vintage"), ("glacier-blue.png", "Glacier Blue"), ("pecan.png", "Pecan"),
                ("enamel-cream.png", "Polished Enamel Cream"), ("enamel-black.png", "Polished Enamel Black (default)")]
    cells = []
    for row in (finishes[:4], finishes[4:]):
        cells += [[img(f, 0.5 * inch) for f, _ in row], [P(n, "caption") for _, n in row]]
    st += [P("Faceplate finishes", "h1"), Rule(), Spacer(1, 6),
           P("Pick a finish with the eight small round swatches at the <b>bottom left of the faceplate</b>. The selected swatch "
             "has an amber ring and its name is shown beside the swatches. You can also right-click the faceplate, or click "
             "the HB500 nameplate, and choose from the menu."),
           Table(cells, colWidths=[1.625 * inch] * 4),
           Spacer(1, 8),
           table([["Finish", "Look", "Lettering", "Knob caps"],
                  ["Silver", "Brushed aluminium", "Black", "Aluminium"],
                  ["Gunmetal Blue", "Dark blued steel, brushed", "White", "Blued steel"],
                  ["Burnt Orange", "Brushed burnt-orange metal", "White", "Bronze"],
                  ["Vintage", "Aged champagne brass, brushed, with darker worn edges and a light patina", "Dark brown", "Brass"],
                  ["Glacier Blue", "Pale icy-blue brushed metal", "Navy", "Aluminium"],
                  ["Pecan", "Warm pecan-brown brushed metal", "Cream", "Bronze"],
                  ["Polished Enamel Cream", "Glossy cream enamel with soft reflections (not brushed)", "Black", "Aluminium"],
                  ["Polished Enamel Black (default)", "Deep gloss black enamel with soft reflections and a fine orange-peel texture (not brushed)", "Cream", "Aluminium"]],
                 [1.45 * inch, 2.85 * inch, 1.0 * inch, 1.2 * inch]),
           Spacer(1, 6),
           P("\"Humble Bexar Audio\" is printed at the top of every finish. The finish only changes the look, never the sound. "
             "It's saved with your session, and the last finish you choose becomes the default for new instances. "
             "That default is kept in <font name='Fira-Semi'>~/Library/Application Support/Humble Bexar Audio/HB500.settings</font> "
             "on a Mac and <font name='Fira-Semi'>%APPDATA%\\Humble Bexar Audio\\HB500.settings</font> on Windows."),
           PageBreak()]

    # ---- 7 Starting settings
    st += [P("Starting settings", "h1"), Rule(), Spacer(1, 6),
           P("Set the input so the VU swings around 0 first. Then start here and adjust by ear."),
           table([["Source", "GAIN", "TONE", "OUTPUT", "Notes"],
                  ["Vocal, clean and present", "+3 to +6", "Bright 1\u20132", "\u22123 to \u22126", "Adds body and a little edge without obvious distortion."],
                  ["Vocal with attitude", "+12 to +15", "Bright 1", "\u221212", "PEAK should flicker on the loudest words."],
                  ["Kick and snare", "+10 to +14", "Flat", "\u221210", "Rounds off transients and adds punch. Try \u00d8 on snare bottom."],
                  ["Bass DI", "+8 to +12", "Dark 1\u20132", "\u22128 to \u221210", "The transformer thickens the low end as you push it."],
                  ["Acoustic guitar", "+2 to +4", "Bright 2", "\u22122 to \u22124", "Keeps it open; TONE lifts the strings."],
                  ["Electric guitar", "+6 to +9", "Dark 1", "\u22126", "Smooths fizz from amp sims."],
                  ["Synths and keys", "+6", "Flat", "\u22126", "Adds weight and glue to thin sounds."],
                  ["Drum bus (parallel)", "+20 to +24", "Bright 1", "\u221218", "Heavy colour. Put it on a send and blend in to taste."],
                  ["Every channel, \"console\" style", "+2 to +4", "Flat", "match", "Subtle, cumulative glue across a whole mix."]],
                 [1.55 * inch, 0.8 * inch, 0.8 * inch, 0.8 * inch, 2.55 * inch]),
           tip("Compare at equal loudness. Louder almost always sounds \"better\" for a moment, so match levels with OUTPUT "
               "before you switch IN on and off."),
           PageBreak()]

    # ---- 8 Troubleshooting
    st += [P("Troubleshooting", "h1"), Rule(), Spacer(1, 6),
           table([["Problem", "What to do"],
                  ["HB500 doesn't appear in Logic", "Open <b>Logic Pro \u2192 Settings \u2192 Plug-in Manager</b>, find Humble Bexar Audio "
                   "\u2192 HB500 and click <b>Reset &amp; Rescan Selection</b>. Then restart Logic."],
                  ["It doesn't appear in another DAW", "Run the DAW's plug-in rescan and make sure VST3 scanning is on. Check the files "
                   "are in the folders listed under Installing."],
                  ["macOS blocks the installer", "System Settings \u2192 Privacy &amp; Security \u2192 Open Anyway (macOS 12 and earlier: System "
                   "Preferences \u2192 Security &amp; Privacy). Or Control-click the file and choose Open."],
                  ["Windows SmartScreen warning", "Click <b>More info \u2192 Run anyway</b>."],
                  ["The needle hardly moves", "The input is quiet for the reference. Click the meter for \u221220 dBFS, or raise the level feeding the track."],
                  ["The needle pins in the red", "Click the meter for \u221214 dBFS, or lower the clip gain or input level."],
                  ["PEAK is always on", "GAIN is very high for this source. Turn it down, or accept it if you want the distortion."],
                  ["Everything is louder", "Turn OUTPUT down by about as much as you turned GAIN up."],
                  ["The low end gets woolly", "The output transformer saturates bass first. Lower GAIN a little or turn TONE toward Bright."],
                  ["No change in sound", "Check the IN LED is green and that the DAW isn't bypassing the plug-in. With GAIN at 0 and TONE "
                   "Flat, HB500 is meant to be nearly transparent."],
                  ["The window is too big or small", "Drag the bottom-right corner. It keeps its proportions from 50 % to 150 %."],
                  ["iOS app stops opening", "Apps installed from Xcode with a free Apple account expire after 7 days. Reinstall, or use TestFlight."]],
                 [2.0 * inch, 4.5 * inch]),
           PageBreak()]

    # ---- 9 Uninstalling + 10 Specs
    st += [P("Uninstalling", "h1"), Rule(), Spacer(1, 6),
           P("macOS", "h2"),
           P("Delete these items, then restart your DAW:"),
           B("/Library/Audio/Plug-Ins/Components/HB500.component"),
           B("/Library/Audio/Plug-Ins/VST3/HB500.vst3"),
           B("/Applications/Humble Bexar Audio/HB500 User Guide.pdf"),
           B("optional: ~/Library/Application Support/Humble Bexar Audio/HB500.settings"),
           P("Windows", "h2"),
           P("Open <b>Settings \u2192 Apps</b>, choose <b>HB500</b> and click <b>Uninstall</b>, or use <b>Uninstall HB500</b> "
             "in the Start menu. To remove the saved finish too, delete %APPDATA%\\Humble Bexar Audio\\HB500.settings."),
           P("iPhone and iPad", "h2"),
           P("Touch and hold the HB500 app icon and choose <b>Remove App</b>. The AUv3 effect is removed with it."),
           PageBreak(),
           P("Specifications", "h1"), Rule(), Spacer(1, 6),
           table([["Item", "Detail"],
                  ["Formats", "AU and VST3 (macOS), VST3 and standalone (Windows), AUv3 (iOS/iPadOS)"],
                  ["Systems", "macOS 10.13 High Sierra or later, universal (Apple Silicon + Intel); Windows 10/11 64-bit; iOS/iPadOS 12 or later"],
                  ["Channels", "Mono or stereo"],
                  ["Sample rates", "44.1 kHz to 192 kHz"],
                  ["Processing", "4\u00d7 oversampled gain stage and transformer; 64-bit internal maths"],
                  ["Latency", "A few samples from the oversampling filters, reported to the DAW and compensated automatically"],
                  ["Frequency response", "Within \u00b10.25 dB, 20 Hz \u2013 20 kHz at GAIN 0, TONE Flat (at 44.1 kHz the oversampling filters may roll off slightly right at the top)"],
                  ["Distortion", "About 0.1 % THD at 0 VU, GAIN 0; several percent when driven (2nd and 3rd harmonics, more on low frequencies)"],
                  ["Gain stage limit", "+2 dBFS (about 20 dB above 0 VU at the \u221218 dBFS reference)"],
                  ["VU ballistics", "99 % in 300 ms, about 1.25 % overshoot"],
                  ["Plug-in codes", "Manufacturer Hmbx, plug-in Msnp"]],
                 [1.6 * inch, 4.9 * inch]),
           Spacer(1, 12),
           P("HB500 is an independent design inspired by classic 500-series preamp modules. It isn't affiliated with "
             "any hardware maker and doesn't use their names, artwork or code. Fira Sans is used under the SIL Open Font License.",
             "small")]

    doc.build(st)
    print("wrote", OUT)

if __name__ == "__main__":
    build()
