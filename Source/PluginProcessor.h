#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "MissionDSP.h"

namespace ids
{
    inline constexpr const char* gain   = "gain";
    inline constexpr const char* tone   = "tone";
    inline constexpr const char* output = "output";
    inline constexpr const char* phase  = "phase";
    inline constexpr const char* in     = "in";
    inline constexpr const char* vuRef  = "vuref";
}

// Faceplate finishes. Black Enamel is the Mission Pre default.
enum class Finish { blackEnamel = 0, silver, gunmetalBlue, burntOrange, vintage };
constexpr int kNumFinishes = 5;
const char* finishName (Finish f);

class MissionPreProcessor : public juce::AudioProcessor
{
public:
    MissionPreProcessor();
    ~MissionPreProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    using AudioProcessor::processBlock;
    using AudioProcessor::processBlockBypassed;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void processBlockBypassed (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return "Default"; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState apvts;

    // meters, read by the editor
    std::atomic<float> vuReading { -40.0f };   // VU dB, 0 = reference
    std::atomic<bool>  peakLit { false };
    float getVuReferenceDbfs() const;

    // faceplate finish (look only; saved with the session and as the default for new instances)
    Finish getFinish() const { return finish; }
    void setFinish (Finish f);

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    void updateParameters();
    void process (juce::AudioBuffer<float>&, bool forceBypass);

    mission::Preamp preamp;
    mission::VuMeter vu;
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampler;
    static constexpr int kOversampleStages = 2;   // 4x

    std::atomic<float>* pGain = nullptr;
    std::atomic<float>* pTone = nullptr;
    std::atomic<float>* pOutput = nullptr;
    std::atomic<float>* pPhase = nullptr;
    std::atomic<float>* pIn = nullptr;
    std::atomic<float>* pVuRef = nullptr;
    float lastVuRef = -1000.0f;

    Finish finish = Finish::blackEnamel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MissionPreProcessor)
};

// Remembers the last finish picked, for new instances.
namespace settings
{
    Finish loadDefaultFinish();
    void saveDefaultFinish (Finish);
}
