#include "PluginEditor.h"

HelloGainEditor::HelloGainEditor (HelloGainProcessor& p)
    : AudioProcessorEditor (p),
      gainAttachment (p.parameters, "gain", gainKnob)
{
    gainKnob.setTextValueSuffix (" dB");
    gainKnob.setDoubleClickReturnValue (true, 0.0);
    addAndMakeVisible (gainKnob);
    setSize (260, 280);
}

void HelloGainEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff20242b));
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (22.0f));
    g.drawText ("HelloGain", getLocalBounds().removeFromTop (50), juce::Justification::centred);
}

void HelloGainEditor::resized()
{
    gainKnob.setBounds (getLocalBounds().withTrimmedTop (50).reduced (20, 10));
}
