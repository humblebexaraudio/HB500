#include "PluginProcessor.h"
#include "PluginEditor.h"

const char* finishName (Finish f)
{
    switch (f)
    {
        case Finish::silver:       return "Silver";
        case Finish::gunmetalBlue: return "Gunmetal Blue";
        case Finish::burntOrange:  return "Burnt Orange";
        case Finish::vintage:      return "Vintage";
        case Finish::glacierBlue:  return "Glacier Blue";
        case Finish::pecan:        return "Pecan";
        case Finish::enamelCream:  return "Polished Enamel Cream";
        case Finish::enamelBlack:  return "Polished Enamel Black";
    }
    return "Polished Enamel Black";
}

const char* finishShortName (Finish f)
{
    switch (f)
    {
        case Finish::enamelCream: return "Enamel Cream";
        case Finish::enamelBlack: return "Enamel Black";
        default:                  return finishName (f);
    }
}

namespace settings
{
    static juce::PropertiesFile::Options options()
    {
        juce::PropertiesFile::Options o;
        o.applicationName = "HB500";
        o.folderName = "Humble Bexar Audio";
        o.filenameSuffix = ".settings";
        o.osxLibrarySubFolder = "Application Support";
        return o;
    }

    Finish loadDefaultFinish()
    {
       #if HB500_RENDER_ONLY
        return kDefaultFinish;
       #else
        juce::PropertiesFile file (options());
        return (Finish) juce::jlimit (0, kNumFinishes - 1, file.getIntValue ("finish", (int) kDefaultFinish));
       #endif
    }

    void saveDefaultFinish (Finish f)
    {
       #if ! HB500_RENDER_ONLY
        juce::PropertiesFile file (options());
        file.setValue ("finish", (int) f);
        file.saveIfNeeded();
       #else
        juce::ignoreUnused (f);
       #endif
    }
}

HB500Processor::HB500Processor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "HB500", createLayout())
{
    pGain   = apvts.getRawParameterValue (ids::gain);
    pTone   = apvts.getRawParameterValue (ids::tone);
    pOutput = apvts.getRawParameterValue (ids::output);
    pPhase  = apvts.getRawParameterValue (ids::phase);
    pIn     = apvts.getRawParameterValue (ids::in);
    pVuRef  = apvts.getRawParameterValue (ids::vuRef);
    finish  = settings::loadDefaultFinish();
}

juce::AudioProcessorValueTreeState::ParameterLayout HB500Processor::createLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;

    auto dbText = [] (float v, int) { return (v > 0.0f ? "+" : "") + String (v, 1) + " dB"; };
    auto dbValue = [] (const String& t) { return t.retainCharacters ("+-.0123456789").getFloatValue(); };

    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { ids::gain, 1 }, "Gain",
        NormalisableRange<float> (-12.0f, 30.0f, 0.5f), 0.0f,
        AudioParameterFloatAttributes().withLabel ("dB").withStringFromValueFunction (dbText).withValueFromStringFunction (dbValue)));

    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { ids::tone, 1 }, "Tone",
        NormalisableRange<float> (-5.0f, 5.0f, 0.1f), 0.0f,
        AudioParameterFloatAttributes().withLabel ("dB")
            .withStringFromValueFunction ([] (float v, int)
            {
                if (std::abs (v) < 0.05f) return String ("Flat");
                return (v > 0 ? "Bright " : "Dark ") + String (std::abs (v), 1) + " dB";
            })
            .withValueFromStringFunction ([] (const String& t)
            {
                const float v = t.retainCharacters (".0123456789").getFloatValue();
                return (t.containsIgnoreCase ("dark") || t.trimStart().startsWithChar ('-')) ? -v : v;
            })));

    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { ids::output, 1 }, "Output",
        NormalisableRange<float> (-24.0f, 12.0f, 0.5f), 0.0f,
        AudioParameterFloatAttributes().withLabel ("dB").withStringFromValueFunction (dbText).withValueFromStringFunction (dbValue)));

    p.push_back (std::make_unique<AudioParameterBool> (ParameterID { ids::phase, 1 }, "Polarity", false));
    p.push_back (std::make_unique<AudioParameterBool> (ParameterID { ids::in, 1 }, "In", true));
    p.push_back (std::make_unique<AudioParameterChoice> (ParameterID { ids::vuRef, 1 }, "VU Reference",
        StringArray { "-20 dBFS", "-18 dBFS", "-14 dBFS" }, 1));

    return { p.begin(), p.end() };
}

float HB500Processor::getVuReferenceDbfs() const
{
    static constexpr float refs[] = { -20.0f, -18.0f, -14.0f };
    return refs[juce::jlimit (0, 2, (int) pVuRef->load())];
}

bool HB500Processor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& out = layouts.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainInputChannelSet() == out;
}

void HB500Processor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    const int channels = juce::jmax (1, getTotalNumOutputChannels());
    oversampler = std::make_unique<juce::dsp::Oversampling<float>> (
        (size_t) channels, (size_t) kOversampleStages,
        juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, true);
    oversampler->initProcessing ((size_t) samplesPerBlock);
    setLatencySamples ((int) oversampler->getLatencyInSamples());

    updateParameters();
    preamp.prepare (sampleRate * (1 << kOversampleStages));
    preamp.snapParameters();

    vu.prepare (sampleRate);
    vu.setReferenceDbfs (getVuReferenceDbfs());
    lastVuRef = getVuReferenceDbfs();
}

void HB500Processor::updateParameters()
{
    preamp.setGainDb (pGain->load());
    preamp.setToneDb (pTone->load());
    preamp.setOutputDb (pOutput->load());
    preamp.setPolarityInvert (pPhase->load() > 0.5f);
    preamp.setEngaged (pIn->load() > 0.5f);
}

void HB500Processor::process (juce::AudioBuffer<float>& buffer, bool forceBypass)
{
    juce::ScopedNoDenormals noDenormals;
    const int numCh = juce::jmin (buffer.getNumChannels(), getTotalNumOutputChannels());
    const int n = buffer.getNumSamples();
    for (int c = getTotalNumInputChannels(); c < buffer.getNumChannels(); ++c)
        buffer.clear (c, 0, n);
    if (numCh == 0 || n == 0 || oversampler == nullptr)
        return;

    // ---- input VU (before GAIN)
    const float ref = getVuReferenceDbfs();
    if (! juce::exactlyEqual (ref, lastVuRef)) { vu.setReferenceDbfs (ref); lastVuRef = ref; }
    for (int i = 0; i < n; ++i)
    {
        float a = 0.0f;
        for (int c = 0; c < numCh; ++c) a = juce::jmax (a, std::abs (buffer.getSample (c, i)));
        vu.push (a);
    }
    vuReading.store ((float) vu.readingVu());

    // ---- preamp at 4x
    updateParameters();
    if (forceBypass) preamp.setEngaged (false);

    juce::dsp::AudioBlock<float> block (buffer.getArrayOfWritePointers(), (size_t) numCh, (size_t) n);
    auto up = oversampler->processSamplesUp (block);
    float* ptrs[hb500::Preamp::kMaxChannels] = {};
    const int upCh = juce::jmin ((int) up.getNumChannels(), hb500::Preamp::kMaxChannels);
    for (int c = 0; c < upCh; ++c) ptrs[c] = up.getChannelPointer ((size_t) c);
    preamp.process (ptrs, upCh, (int) up.getNumSamples());
    oversampler->processSamplesDown (block);

    peakLit.store (preamp.peakLit());
}

void HB500Processor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    process (buffer, false);
}

// Host bypass: same path with the preamp switched out, so latency stays the same and it's click-free.
void HB500Processor::processBlockBypassed (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    process (buffer, true);
}

void HB500Processor::setFinish (Finish f)
{
    finish = f;
    settings::saveDefaultFinish (f);
}

void HB500Processor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = apvts.copyState();
    state.setProperty ("finish", (int) finish, nullptr);
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, dest);
}

void HB500Processor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
    {
        auto state = juce::ValueTree::fromXml (*xml);
        if (state.hasType (apvts.state.getType()))
        {
            if (state.hasProperty ("finish"))
                finish = (Finish) juce::jlimit (0, kNumFinishes - 1, (int) state.getProperty ("finish"));
            apvts.replaceState (state);
        }
    }
}

juce::AudioProcessorEditor* HB500Processor::createEditor()
{
    return new HB500Editor (*this);
}

#if ! HB500_RENDER_ONLY
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HB500Processor();
}
#endif
