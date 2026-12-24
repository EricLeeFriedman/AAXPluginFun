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
    void setupKnob (juce::Slider& knob, juce::Label& label, const juce::String& name,
                    const juce::String& suffix, double defaultValue);

    juce::Slider gainKnob { juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow };
    juce::Slider delayTimeKnob { juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow };
    juce::Slider delayFeedbackKnob { juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow };
    juce::Slider delayMixKnob { juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow };

    juce::Label gainLabel;
    juce::Label delayTimeLabel;
    juce::Label delayFeedbackLabel;
    juce::Label delayMixLabel;

    // Link each knob to its parameter. Declared last so they are destroyed before the knobs.
    juce::AudioProcessorValueTreeState::SliderAttachment gainAttachment;
    juce::AudioProcessorValueTreeState::SliderAttachment delayTimeAttachment;
    juce::AudioProcessorValueTreeState::SliderAttachment delayFeedbackAttachment;
    juce::AudioProcessorValueTreeState::SliderAttachment delayMixAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HelloGainEditor)
};
