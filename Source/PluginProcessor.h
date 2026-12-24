#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

class HelloGainProcessor final : public juce::AudioProcessor
{
public:
    static constexpr float minDb = -60.0f; // The bottom of the knob is silence.
    static constexpr float maxDb = 12.0f;

    static constexpr float minDelayMs = 1.0f;
    static constexpr float maxDelayMs = 2000.0f;
    static constexpr float defaultDelayMs = 250.0f;
    static constexpr float maxFeedbackPercent = 95.0f; // Stay below 100% so feedback never runs away.
    static constexpr float defaultFeedbackPercent = 35.0f;
    static constexpr float defaultDelayMixPercent = 0.0f; // Dry by default so old sessions and 0 dB bypass stay untouched.

    HelloGainProcessor();

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void reset() override;
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using juce::AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override;

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState parameters;

private:
    float targetGain() const;
    float targetDelaySamples() const;
    float targetFeedback() const;
    float targetDelayMix() const;

    std::atomic<float>* gainDb = nullptr;
    std::atomic<float>* delayTimeMs = nullptr;
    std::atomic<float>* delayFeedbackPercent = nullptr;
    std::atomic<float>* delayMixPercent = nullptr;

    juce::SmoothedValue<float> smoothedGain;
    juce::SmoothedValue<float> smoothedDelaySamples;
    juce::SmoothedValue<float> smoothedFeedback;
    juce::SmoothedValue<float> smoothedDelayMix;

    // Circular buffer holding past samples for each channel, allocated in prepareToPlay.
    juce::AudioBuffer<float> delayBuffer;
    int writePosition = 0;
    double currentSampleRate = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HelloGainProcessor)
};
