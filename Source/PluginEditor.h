#pragma once

#include "PluginProcessor.h"
#include <juce_gui_basics/juce_gui_basics.h>

class HelloGainEditor final : public juce::AudioProcessorEditor
{
public:
    explicit HelloGainEditor (HelloGainProcessor&);

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    juce::Slider gainKnob { juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow };

    // Links the knob to the "gain" parameter. Declared last so it is destroyed before the knob.
    juce::AudioProcessorValueTreeState::SliderAttachment gainAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HelloGainEditor)
};
