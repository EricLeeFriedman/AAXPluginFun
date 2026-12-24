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

    // A skew below 1.0 gives finer control over short and medium echo times while still reaching 2000 ms.
    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "delayTime", 1 },
        "Delay Time",
        juce::NormalisableRange<float> (HelloGainProcessor::minDelayMs, HelloGainProcessor::maxDelayMs, 1.0f, 0.4f),
        HelloGainProcessor::defaultDelayMs,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "delayFeedback", 1 },
        "Feedback",
        juce::NormalisableRange<float> (0.0f, HelloGainProcessor::maxFeedbackPercent, 1.0f),
        HelloGainProcessor::defaultFeedbackPercent,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "delayMix", 1 },
        "Delay Mix",
        juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f),
        HelloGainProcessor::defaultDelayMixPercent,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    return layout;
}

HelloGainProcessor::HelloGainProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "HelloGain", createLayout()),
      gainDb (parameters.getRawParameterValue ("gain")),
      delayTimeMs (parameters.getRawParameterValue ("delayTime")),
      delayFeedbackPercent (parameters.getRawParameterValue ("delayFeedback")),
      delayMixPercent (parameters.getRawParameterValue ("delayMix"))
{
}

float HelloGainProcessor::targetGain() const
{
    // Apple Silicon can turn a knob at 0 dB into 0.0000009 dB, so round to the knob's 0.1 dB steps.
    const auto db = std::round (gainDb->load() * 10.0f) / 10.0f;
    return juce::Decibels::decibelsToGain (db, minDb);
}

float HelloGainProcessor::targetDelaySamples() const
{
    const auto ms = juce::jlimit (minDelayMs, maxDelayMs, std::round (delayTimeMs->load()));
    const auto maxSamples = static_cast<float> (std::max (1, delayBuffer.getNumSamples() - 2));
    return juce::jlimit (1.0f, maxSamples, static_cast<float> (ms * 0.001 * currentSampleRate));
}

float HelloGainProcessor::targetFeedback() const
{
    const auto percent = juce::jlimit (0.0f, maxFeedbackPercent, std::round (delayFeedbackPercent->load()));
    return percent * 0.01f;
}

float HelloGainProcessor::targetDelayMix() const
{
    const auto percent = juce::jlimit (0.0f, 100.0f, std::round (delayMixPercent->load()));
    return percent * 0.01f;
}

void HelloGainProcessor::prepareToPlay (double sampleRate, int)
{
    currentSampleRate = sampleRate;

    // Pre-allocate the circular delay buffer here (never inside processBlock).
    // Two extra guard samples give linear interpolation room at the maximum delay time.
    const int numChannels = std::max (2, std::max (getTotalNumInputChannels(), getTotalNumOutputChannels()));
    const int bufferLength = static_cast<int> (std::ceil (sampleRate * (maxDelayMs / 1000.0))) + 2;
    delayBuffer.setSize (numChannels, bufferLength, false, true, false);
    delayBuffer.clear();
    writePosition = 0;

    // Glide to new gain, feedback, mix and delay-time values so turning knobs does not click.
    smoothedGain.reset (sampleRate, 0.02);
    smoothedGain.setCurrentAndTargetValue (targetGain());

    smoothedDelaySamples.reset (sampleRate, 0.05);
    smoothedDelaySamples.setCurrentAndTargetValue (targetDelaySamples());

    smoothedFeedback.reset (sampleRate, 0.02);
    smoothedFeedback.setCurrentAndTargetValue (targetFeedback());

    smoothedDelayMix.reset (sampleRate, 0.02);
    smoothedDelayMix.setCurrentAndTargetValue (targetDelayMix());
}

void HelloGainProcessor::reset()
{
    delayBuffer.clear();
    writePosition = 0;
    smoothedGain.setCurrentAndTargetValue (targetGain());
    smoothedDelaySamples.setCurrentAndTargetValue (targetDelaySamples());
    smoothedFeedback.setCurrentAndTargetValue (targetFeedback());
    smoothedDelayMix.setCurrentAndTargetValue (targetDelayMix());
}

bool HelloGainProcessor::isBusesLayoutSupported (const BusesLayout& layout) const
{
    const auto out = layout.getMainOutputChannelSet();
    return (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo())
        && layout.getMainInputChannelSet() == out;
}

double HelloGainProcessor::getTailLengthSeconds() const
{
    if (targetDelayMix() <= 0.0f)
        return 0.0;

    const double delaySeconds = juce::jlimit (minDelayMs, maxDelayMs, std::round (delayTimeMs->load())) * 0.001;
    const double feedback = targetFeedback();
    if (feedback <= 0.0)
        return delaySeconds;

    // Estimate how long the feedback repeats take to decay by 60 dB (amplitude <= 0.001).
    const double repeats = std::log (0.001) / std::log (feedback);
    return delaySeconds * std::max (1.0, repeats);
}

// Runs on the audio thread: no locks, memory allocation or file access in here.
void HelloGainProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();
    const int numChannels = std::min (buffer.getNumChannels(), delayBuffer.getNumChannels());
    const int delayBufferLength = delayBuffer.getNumSamples();

    smoothedDelaySamples.setTargetValue (targetDelaySamples());
    smoothedFeedback.setTargetValue (targetFeedback());
    smoothedDelayMix.setTargetValue (targetDelayMix());

    if (delayBufferLength > 2 && numChannels > 0)
    {
        const auto delayBufferLengthFloat = static_cast<float> (delayBufferLength);

        for (int i = 0; i < numSamples; ++i)
        {
            const float delaySamples = smoothedDelaySamples.getNextValue();
            const float feedback = smoothedFeedback.getNextValue();
            const float mix = smoothedDelayMix.getNextValue();

            // Read from a fractional sample position behind writePosition and blend the two nearest samples.
            float readPosition = static_cast<float> (writePosition) - delaySamples;
            if (readPosition < 0.0f)
                readPosition += delayBufferLengthFloat;

            const int index0 = static_cast<int> (readPosition) % delayBufferLength;
            const int index1 = (index0 + 1) % delayBufferLength;
            const float frac = readPosition - std::floor (readPosition);

            for (int ch = 0; ch < numChannels; ++ch)
            {
                auto* channelData = buffer.getWritePointer (ch);
                auto* delayData = delayBuffer.getWritePointer (ch);

                const float dry = channelData[i];
                const float delayed = delayData[index0] + frac * (delayData[index1] - delayData[index0]);

                // Feed the dry signal plus attenuated echo back into the circular buffer.
                delayData[writePosition] = dry + delayed * feedback;

                // Leave dry audio untouched at 0% mix so 0 dB stays bit-exact.
                if (mix > 0.0f)
                    channelData[i] = dry * (1.0f - mix) + delayed * mix;
            }

            if (++writePosition >= delayBufferLength)
                writePosition = 0;
        }
    }

    // Apply output gain after the delay so turning Gain to -60 dB silences both dry audio and delay tails.
    smoothedGain.setTargetValue (targetGain());
    smoothedGain.applyGain (buffer, numSamples);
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
