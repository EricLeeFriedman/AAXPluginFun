#include "PluginProcessor.h"
#include "PluginEditor.h"

static juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "gain", 1 },
        "Gain",
        juce::NormalisableRange<float> (HelloGainProcessor::minDb, HelloGainProcessor::maxDb, 0.1f),
        0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    return layout;
}

HelloGainProcessor::HelloGainProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "HelloGain", createLayout()),
      gainDb (parameters.getRawParameterValue ("gain"))
{
}

float HelloGainProcessor::targetGain() const
{
    // Apple Silicon can turn a knob at 0 dB into 0.0000009 dB, so round to the knob's 0.1 dB steps.
    const auto db = std::round (gainDb->load() * 10.0f) / 10.0f;
    return juce::Decibels::decibelsToGain (db, minDb);
}

void HelloGainProcessor::prepareToPlay (double sampleRate, int)
{
    // Glide to a new gain over 20 ms, because a sudden jump would click.
    smoothedGain.reset (sampleRate, 0.02);
    smoothedGain.setCurrentAndTargetValue (targetGain());
}

bool HelloGainProcessor::isBusesLayoutSupported (const BusesLayout& layout) const
{
    const auto out = layout.getMainOutputChannelSet();
    return (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo())
        && layout.getMainInputChannelSet() == out;
}

// Runs on the audio thread: no locks, memory allocation or file access in here.
void HelloGainProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    smoothedGain.setTargetValue (targetGain());
    smoothedGain.applyGain (buffer, buffer.getNumSamples());
}

juce::AudioProcessorEditor* HelloGainProcessor::createEditor()
{
    return new HelloGainEditor (*this);
}

void HelloGainProcessor::getStateInformation (juce::MemoryBlock& destination)
{
    if (auto xml = parameters.copyState().createXml())
        copyXmlToBinary (*xml, destination);
}

void HelloGainProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (parameters.state.getType()))
            parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HelloGainProcessor();
}
