// Headless faceplate renderer: draws the real editor into PNGs for the user guide and README.
//   cmake -B build-render -DMISSION_RENDER_TOOL=ON && cmake --build build-render --target MissionRender
//   ./build-render/MissionRender_artefacts/MissionRender docs/images
#include <juce_gui_extra/juce_gui_extra.h>
#include "../Source/PluginProcessor.h"
#include "../Source/PluginEditor.h"

static void setParam (MissionPreProcessor& p, const char* id, float value)
{
    auto* prm = p.apvts.getParameter (id);
    prm->setValueNotifyingHost (prm->convertTo0to1 (value));
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    const juce::File outDir = juce::File::getCurrentWorkingDirectory().getChildFile (argc > 1 ? argv[1] : "docs/images");
    outDir.createDirectory();
    const float scale = argc > 2 ? (float) std::atof (argv[2]) : 2.0f;

    struct Shot { Finish finish; const char* file; float gain, tone, out, vu; bool peak, help, phase; };
    const Shot shots[] = {
        { Finish::blackEnamel,  "black-enamel.png",  9.0f,  1.5f, -4.0f, -1.5f, false, false, false },
        { Finish::silver,       "silver.png",        9.0f,  1.5f, -4.0f, -1.5f, false, false, false },
        { Finish::gunmetalBlue, "gunmetal-blue.png", 9.0f,  1.5f, -4.0f, -1.5f, false, false, false },
        { Finish::burntOrange,  "burnt-orange.png",  9.0f,  1.5f, -4.0f, -1.5f, false, false, false },
        { Finish::vintage,      "vintage.png",       9.0f,  1.5f, -4.0f, -1.5f, false, false, false },
        { Finish::blackEnamel,  "driven.png",       21.0f, -2.0f, -14.0f, 1.8f, true,  false, true  },
        { Finish::blackEnamel,  "instructions.png",  0.0f,  0.0f,  0.0f, -20.0f, false, true, false },
    };

    for (const auto& s : shots)
    {
        MissionPreProcessor proc;
        setParam (proc, ids::gain, s.gain);
        setParam (proc, ids::tone, s.tone);
        setParam (proc, ids::output, s.out);
        setParam (proc, ids::phase, s.phase ? 1.0f : 0.0f);

        std::unique_ptr<juce::AudioProcessorEditor> ed (proc.createEditor());
        auto* editor = dynamic_cast<MissionPreEditor*> (ed.get());
        editor->setSize (MissionPreEditor::kBaseW, MissionPreEditor::kBaseH);
        editor->prepareForRender (s.finish, s.vu, s.peak, s.help);

        auto img = editor->createComponentSnapshot (editor->getLocalBounds(), true, scale);
        const auto file = outDir.getChildFile (s.file);
        file.deleteFile();
        juce::FileOutputStream os (file);
        juce::PNGImageFormat().writeImageToStream (img, os);
        std::printf ("wrote %s (%d x %d)\n", file.getFullPathName().toRawUTF8(), img.getWidth(), img.getHeight());
    }
    return 0;
}
