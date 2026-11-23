#pragma once
#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"

class Faceplate;

// The window is the HB500 module, seated in a 500-series rack slot.
// Everything is drawn in base coordinates (kBaseW x kBaseH) and scaled to the window size.
class HB500Editor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    static constexpr int kBaseW = 300;
    static constexpr int kBaseH = 840;

    explicit HB500Editor (HB500Processor&);
    ~HB500Editor() override;

    void paint (juce::Graphics&) override {}
    void resized() override;

    // used by the screenshot tool
    void prepareForRender (Finish, float vuDb, bool peakLit, bool showInstructions);

private:
    void timerCallback() override;

    HB500Processor& processor;
    std::unique_ptr<Faceplate> content;
    juce::TooltipWindow tooltips { this, 700 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HB500Editor)
};
