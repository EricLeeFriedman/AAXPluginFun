#include "PluginProcessor.h"

#include <cmath>
#include <iostream>

static int failures = 0;

static void check (bool passed, const char* name)
{
    std::cout << (passed ? "PASS  " : "FAIL  ") << name << std::endl;
    failures += passed ? 0 : 1;
}

static constexpr double sampleRate = 48000.0;
static constexpr int blockSize = 512;

static void setGain (HelloGainProcessor& p, float db)
{
    auto* parameter = p.parameters.getParameter ("gain");
    parameter->setValueNotifyingHost (parameter->convertTo0to1 (db));
}

static juce::AudioBuffer<float> makeSine (int channels)
{
    juce::AudioBuffer<float> buffer (channels, blockSize);
    for (int c = 0; c < channels; ++c)
        for (int i = 0; i < blockSize; ++i) // Each channel gets its own frequency.
            buffer.setSample (c, i, 0.2f * (float) std::sin (juce::MathConstants<double>::twoPi * 440.0 * (c + 1) * i / sampleRate));
    return buffer;
}

// Largest difference between the plugin's output and the input times expectedGain.
static float errorAtGain (float db, float expectedGain, int channels = 2)
{
    HelloGainProcessor p;
    p.setPlayConfigDetails (channels, channels, sampleRate, blockSize);
    setGain (p, db);
    p.prepareToPlay (sampleRate, blockSize);

    const auto input = makeSine (channels);
    auto output = input;
    juce::MidiBuffer midi;
    p.processBlock (output, midi);

    float error = 0.0f;
    for (int c = 0; c < channels; ++c)
        for (int i = 0; i < blockSize; ++i)
            error = std::max (error, std::abs (output.getSample (c, i) - input.getSample (c, i) * expectedGain));
    return error;
}

int main()
{
    juce::ScopedJuceInitialiser_GUI juceInit;

    check (juce::exactlyEqual (errorAtGain (0.0f, 1.0f), 0.0f), "0 dB leaves the audio untouched");
    check (errorAtGain (-6.0f, 0.501187f) < 1.0e-5f, "-6 dB halves the level");
    check (errorAtGain (12.0f, 3.981072f) < 1.0e-5f, "+12 dB raises the level about 4x");
    check (juce::exactlyEqual (errorAtGain (-60.0f, 0.0f), 0.0f), "Bottom of the knob is silent");
    check (errorAtGain (-6.0f, 0.501187f, 1) < 1.0e-5f, "Mono works");

    {
        HelloGainProcessor p;
        p.setPlayConfigDetails (2, 2, sampleRate, blockSize);
        p.prepareToPlay (sampleRate, blockSize);
        setGain (p, -60.0f);

        // A constant input makes any jump in gain show up as a jump between samples.
        float previous = 1.0f, biggestStep = 0.0f;
        juce::MidiBuffer midi;
        for (int block = 0; block < 4; ++block)
        {
            juce::AudioBuffer<float> buffer (2, blockSize);
            for (int c = 0; c < 2; ++c)
                juce::FloatVectorOperations::fill (buffer.getWritePointer (c), 1.0f, blockSize);
            p.processBlock (buffer, midi);
            for (int i = 0; i < blockSize; ++i)
            {
                biggestStep = std::max (biggestStep, std::abs (buffer.getSample (0, i) - previous));
                previous = buffer.getSample (0, i);
            }
        }
        check (biggestStep < 0.002f && std::abs (previous) < 1.0e-6f, "Turning the knob glides without a click");
    }

    {
        HelloGainProcessor saved, loaded;
        setGain (saved, -12.5f);
        juce::MemoryBlock state;
        saved.getStateInformation (state);
        loaded.setStateInformation (state.getData(), (int) state.getSize());
        check (std::abs (loaded.parameters.getRawParameterValue ("gain")->load() + 12.5f) < 0.01f,
               "Saved sessions restore the knob");
    }

    std::cout << (failures == 0 ? "All audio tests passed" : "Audio tests FAILED") << std::endl;
    return failures == 0 ? 0 : 1;
}
