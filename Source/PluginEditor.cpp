#include "PluginEditor.h"

HelloGainEditor::HelloGainEditor (HelloGainProcessor& p)
    : AudioProcessorEditor (p),
      gainAttachment (p.parameters, "gain", gainKnob),
      delayTimeAttachment (p.parameters, "delayTime", delayTimeKnob),
      delayFeedbackAttachment (p.parameters, "delayFeedback", delayFeedbackKnob),
      delayMixAttachment (p.parameters, "delayMix", delayMixKnob)
{
    setupKnob (gainKnob, gainLabel, "Gain", " dB", 0.0);
    setupKnob (delayTimeKnob, delayTimeLabel, "Time", " ms", HelloGainProcessor::defaultDelayMs);
    setupKnob (delayFeedbackKnob, delayFeedbackLabel, "Feedback", " %", HelloGainProcessor::defaultFeedbackPercent);
    setupKnob (delayMixKnob, delayMixLabel, "Mix", " %", HelloGainProcessor::defaultDelayMixPercent);

    setSize (560, 260);
}

void HelloGainEditor::setupKnob (juce::Slider& knob, juce::Label& label, const juce::String& name,
                                 const juce::String& suffix, double defaultValue)
{
    knob.setTextValueSuffix (suffix);
    knob.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 78, 22);
    knob.setDoubleClickReturnValue (true, defaultValue);
    addAndMakeVisible (knob);

    label.setText (name, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setColour (juce::Label::textColourId, juce::Colour (0xffcfd6e0));
    label.setFont (juce::FontOptions (14.0f));
    addAndMakeVisible (label);
}

void HelloGainEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff20242b));

    auto area = getLocalBounds();
    auto header = area.removeFromTop (48);

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (22.0f));
    g.drawText ("HelloGain", header, juce::Justification::centred);

    auto content = area.reduced (16, 8);
    const int gap = 12;
    const int outputWidth = (content.getWidth() - gap) / 4;
    auto outputPanel = content.removeFromLeft (outputWidth);
    content.removeFromLeft (gap);
    auto delayPanel = content;

    auto drawSection = [&] (juce::Rectangle<int> bounds, const juce::String& title)
    {
        g.setColour (juce::Colour (0xff282d36));
        g.fillRoundedRectangle (bounds.toFloat(), 8.0f);

        g.setColour (juce::Colour (0xff8a94a6));
        g.setFont (juce::FontOptions (12.0f));
        g.drawText (title, bounds.withHeight (26), juce::Justification::centred);
    };

    drawSection (outputPanel, "OUTPUT");
    drawSection (delayPanel, "DELAY");
}

void HelloGainEditor::resized()
{
    auto content = getLocalBounds().withTrimmedTop (48).reduced (16, 8);
    const int gap = 12;
    const int outputWidth = (content.getWidth() - gap) / 4;

    auto layoutCell = [] (juce::Rectangle<int> cell, juce::Label& label, juce::Slider& knob)
    {
        cell = cell.reduced (6, 4);
        label.setBounds (cell.removeFromTop (20));
        knob.setBounds (cell);
    };

    auto outputPanel = content.removeFromLeft (outputWidth).withTrimmedTop (24).reduced (4, 6);
    layoutCell (outputPanel, gainLabel, gainKnob);

    content.removeFromLeft (gap);
    auto delayPanel = content.withTrimmedTop (24).reduced (4, 6);
    const int delaySlotWidth = delayPanel.getWidth() / 3;

    layoutCell (delayPanel.removeFromLeft (delaySlotWidth), delayTimeLabel, delayTimeKnob);
    layoutCell (delayPanel.removeFromLeft (delaySlotWidth), delayFeedbackLabel, delayFeedbackKnob);
    layoutCell (delayPanel, delayMixLabel, delayMixKnob);
}
