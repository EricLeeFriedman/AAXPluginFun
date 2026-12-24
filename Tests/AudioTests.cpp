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

static void setParam (HelloGainProcessor& p, const char* id, float value)
{
    auto* parameter = p.parameters.getParameter (id);
    parameter->setValueNotifyingHost (parameter->convertTo0to1 (value));
}

static void setGain (HelloGainProcessor& p, float db)
{
    setParam (p, "gain", db);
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

// Processes a buffer through the plugin in blockSize chunks and returns the full output.
static juce::AudioBuffer<float> renderInBlocks (HelloGainProcessor& p, const juce::AudioBuffer<float>& input)
{
    const int channels = input.getNumChannels();
    const int totalSamples = input.getNumSamples();
    juce::AudioBuffer<float> output (channels, totalSamples);
    juce::MidiBuffer midi;

    for (int offset = 0; offset < totalSamples; offset += blockSize)
    {
        const int count = std::min (blockSize, totalSamples - offset);
        juce::AudioBuffer<float> chunk (channels, count);
        for (int c = 0; c < channels; ++c)
            chunk.copyFrom (c, 0, input, c, offset, count);

        p.processBlock (chunk, midi);

        for (int c = 0; c < channels; ++c)
            output.copyFrom (c, offset, chunk, c, 0, count);
    }
    return output;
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

    // Delay timing and feedback decay on an impulse.
    {
        HelloGainProcessor p;
        p.setPlayConfigDetails (2, 2, sampleRate, blockSize);
        setParam (p, "delayTime", 100.0f);     // 4800 samples at 48 kHz
        setParam (p, "delayFeedback", 50.0f);  // Each echo is half as loud as the last
        setParam (p, "delayMix", 50.0f);
        p.prepareToPlay (sampleRate, blockSize);

        const int delaySamples = 4800;
        juce::AudioBuffer<float> input (2, delaySamples * 4);
        input.clear();
        input.setSample (0, 0, 1.0f);
        input.setSample (1, 0, 1.0f);

        const auto output = renderInBlocks (p, input);
        const bool echoesMatch =
            std::abs (output.getSample (0, 0) - 0.5f) < 1.0e-5f
            && std::abs (output.getSample (0, delaySamples) - 0.5f) < 1.0e-5f
            && std::abs (output.getSample (0, delaySamples * 2) - 0.25f) < 1.0e-5f
            && std::abs (output.getSample (0, delaySamples * 3) - 0.125f) < 1.0e-5f
            && std::abs (output.getSample (0, delaySamples / 2)) < 1.0e-6f;
        check (echoesMatch, "Delay repeats arrive on time and decay with feedback");
    }

    // 100% wet with 0% feedback produces a single delayed copy and no dry signal.
    {
        HelloGainProcessor p;
        p.setPlayConfigDetails (2, 2, sampleRate, blockSize);
        setParam (p, "delayTime", 50.0f); // 2400 samples at 48 kHz
        setParam (p, "delayFeedback", 0.0f);
        setParam (p, "delayMix", 100.0f);
        p.prepareToPlay (sampleRate, blockSize);

        const int delaySamples = 2400;
        juce::AudioBuffer<float> input (2, delaySamples * 3);
        input.clear();
        input.setSample (0, 0, 1.0f);
        input.setSample (1, 0, 1.0f);

        const auto output = renderInBlocks (p, input);
        const bool wetOnly =
            std::abs (output.getSample (0, 0)) < 1.0e-6f
            && std::abs (output.getSample (0, delaySamples) - 1.0f) < 1.0e-5f
            && std::abs (output.getSample (0, delaySamples * 2)) < 1.0e-6f;
        check (wetOnly, "100% mix with 0% feedback outputs a single wet echo");
    }

    // Left and right delay lines stay independent (no stereo cross-bleed).
    {
        HelloGainProcessor p;
        p.setPlayConfigDetails (2, 2, sampleRate, blockSize);
        setParam (p, "delayTime", 20.0f); // 960 samples
        setParam (p, "delayFeedback", 0.0f);
        setParam (p, "delayMix", 100.0f);
        p.prepareToPlay (sampleRate, blockSize);

        const int delaySamples = 960;
        juce::AudioBuffer<float> input (2, delaySamples * 2);
        input.clear();
        input.setSample (0, 0, 1.0f);
        input.setSample (1, 100, 0.75f);

        const auto output = renderInBlocks (p, input);
        const bool channelsIndependent =
            std::abs (output.getSample (0, delaySamples) - 1.0f) < 1.0e-5f
            && std::abs (output.getSample (1, delaySamples)) < 1.0e-6f
            && std::abs (output.getSample (1, delaySamples + 100) - 0.75f) < 1.0e-5f
            && std::abs (output.getSample (0, delaySamples + 100)) < 1.0e-6f;
        check (channelsIndependent, "Stereo delay channels stay independent");
    }

    // Mono delay works.
    {
        HelloGainProcessor p;
        p.setPlayConfigDetails (1, 1, sampleRate, blockSize);
        setParam (p, "delayTime", 25.0f); // 1200 samples
        setParam (p, "delayFeedback", 40.0f);
        setParam (p, "delayMix", 50.0f);
        p.prepareToPlay (sampleRate, blockSize);

        const int delaySamples = 1200;
        juce::AudioBuffer<float> input (1, delaySamples * 3);
        input.clear();
        input.setSample (0, 0, 1.0f);

        const auto output = renderInBlocks (p, input);
        const bool monoDelayOk =
            std::abs (output.getSample (0, delaySamples) - 0.5f) < 1.0e-5f
            && std::abs (output.getSample (0, delaySamples * 2) - 0.2f) < 1.0e-5f;
        check (monoDelayOk, "Mono delay works");
    }

    // Gain at -60 dB silences the delay echoes as well as the dry audio.
    {
        HelloGainProcessor p;
        p.setPlayConfigDetails (2, 2, sampleRate, blockSize);
        setGain (p, -60.0f);
        setParam (p, "delayTime", 20.0f);
        setParam (p, "delayFeedback", 50.0f);
        setParam (p, "delayMix", 50.0f);
        p.prepareToPlay (sampleRate, blockSize);

        juce::AudioBuffer<float> input (2, 4096);
        input.clear();
        input.setSample (0, 0, 1.0f);
        input.setSample (1, 0, 1.0f);

        const auto output = renderInBlocks (p, input);
        check (juce::exactlyEqual (output.getMagnitude (0, output.getNumSamples()), 0.0f),
               "Gain at -60 dB silences delay tails too");
    }

    // Turning Delay Mix glides smoothly without clicking.
    {
        HelloGainProcessor p;
        p.setPlayConfigDetails (2, 2, sampleRate, blockSize);
        setParam (p, "delayTime", 100.0f);
        setParam (p, "delayFeedback", 0.0f);
        setParam (p, "delayMix", 0.0f);
        p.prepareToPlay (sampleRate, blockSize);
        setParam (p, "delayMix", 100.0f);

        // Constant 1.0 dry input while the delay buffer is initially silent (0.0),
        // so jumping from 0% to 100% mix should glide smoothly from 1.0 down toward 0.0.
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
        check (biggestStep < 0.002f && std::abs (previous) < 1.0e-5f, "Turning Delay Mix glides without a click");
    }

    // Calling reset() clears pending echoes from the delay line.
    {
        HelloGainProcessor p;
        p.setPlayConfigDetails (2, 2, sampleRate, blockSize);
        setParam (p, "delayTime", 20.0f); // 960 samples
        setParam (p, "delayFeedback", 50.0f);
        setParam (p, "delayMix", 100.0f);
        p.prepareToPlay (sampleRate, blockSize);

        juce::AudioBuffer<float> impulse (2, blockSize);
        impulse.clear();
        impulse.setSample (0, 0, 1.0f);
        impulse.setSample (1, 0, 1.0f);
        juce::MidiBuffer midi;
        p.processBlock (impulse, midi);

        p.reset();

        juce::AudioBuffer<float> silence (2, 2048);
        silence.clear();
        const auto afterReset = renderInBlocks (p, silence);
        check (juce::exactlyEqual (afterReset.getMagnitude (0, afterReset.getNumSamples()), 0.0f),
               "Reset clears the delay buffer");
    }

    // Tail length reflects whether the delay is audible.
    {
        HelloGainProcessor p;
        check (juce::exactlyEqual (p.getTailLengthSeconds(), 0.0), "Dry delay reports zero tail length");
        setParam (p, "delayTime", 250.0f);
        setParam (p, "delayFeedback", 50.0f);
        setParam (p, "delayMix", 40.0f);
        check (p.getTailLengthSeconds() > 2.0, "Active delay reports a positive tail length");
    }

    // Saved sessions restore both gain and delay settings.
    {
        HelloGainProcessor saved, loaded;
        setGain (saved, -12.5f);
        setParam (saved, "delayTime", 375.0f);
        setParam (saved, "delayFeedback", 62.0f);
        setParam (saved, "delayMix", 45.0f);

        juce::MemoryBlock state;
        saved.getStateInformation (state);
        loaded.setStateInformation (state.getData(), (int) state.getSize());

        const bool restored =
            std::abs (loaded.parameters.getRawParameterValue ("gain")->load() + 12.5f) < 0.01f
            && std::abs (loaded.parameters.getRawParameterValue ("delayTime")->load() - 375.0f) < 0.5f
            && std::abs (loaded.parameters.getRawParameterValue ("delayFeedback")->load() - 62.0f) < 0.5f
            && std::abs (loaded.parameters.getRawParameterValue ("delayMix")->load() - 45.0f) < 0.5f;
        check (restored, "Saved sessions restore gain and delay knobs");
    }

    // Max feedback decays over time and never grows out of control.
    {
        HelloGainProcessor p;
        p.setPlayConfigDetails (2, 2, sampleRate, blockSize);
        setParam (p, "delayTime", 10.0f); // 480 samples
        setParam (p, "delayFeedback", HelloGainProcessor::maxFeedbackPercent);
        setParam (p, "delayMix", 100.0f);
        p.prepareToPlay (sampleRate, blockSize);

        const int delaySamples = 480;
        juce::AudioBuffer<float> input (2, delaySamples * 25);
        input.clear();
        input.setSample (0, 0, 1.0f);
        input.setSample (1, 0, 1.0f);

        const auto output = renderInBlocks (p, input);
        const float firstEcho = std::abs (output.getSample (0, delaySamples));
        const float twentiethEcho = std::abs (output.getSample (0, delaySamples * 20));
        const float overallPeak = output.getMagnitude (0, output.getNumSamples());
        check (overallPeak <= 1.0001f && twentiethEcho < firstEcho * 0.5f,
               "Maximum feedback stays bounded and decays");
    }

    // Sessions saved before the delay existed restore Gain and default Delay Mix to 0%.
    {
        juce::ValueTree oldState ("HelloGain");
        juce::ValueTree gainParam ("PARAM");
        gainParam.setProperty ("id", "gain", nullptr);
        gainParam.setProperty ("value", -6.0f, nullptr);
        oldState.appendChild (gainParam, nullptr);

        juce::MemoryBlock state;
        if (auto xml = oldState.createXml())
            juce::AudioProcessor::copyXmlToBinary (*xml, state);

        HelloGainProcessor loaded;
        setParam (loaded, "delayMix", 50.0f);
        loaded.setStateInformation (state.getData(), (int) state.getSize());

        const bool legacyOk =
            std::abs (loaded.parameters.getRawParameterValue ("gain")->load() + 6.0f) < 0.01f
            && std::abs (loaded.parameters.getRawParameterValue ("delayMix")->load()) < 0.01f;
        check (legacyOk, "Old gain-only sessions load cleanly with delay off");
    }

    std::cout << (failures == 0 ? "All audio tests passed" : "Audio tests FAILED") << std::endl;
    return failures == 0 ? 0 : 1;
}
