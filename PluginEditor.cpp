#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p), point(&patch_bay)
{
    juce::ignoreUnused (processorRef);

    sliderSetup(osc_waveform);

    sliderSetup(filter_cutoff);
    sliderSetup(filter_resonance);
    sliderSetup(filter_overdrive);
    sliderSetup(filter_character);

    addAndMakeVisible(&point);

    setSize (1200, 1200);

    startTimer(25);
}

void AudioPluginAudioProcessorEditor::sliderSetup(juce::Slider& slider) {
    slider.setSliderStyle (juce::Slider::RotaryVerticalDrag);
    slider.setRange (0.0, 1.0, 0.0001);
    slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 90, 0);
    slider.setPopupDisplayEnabled (true, true, this);
    slider.setValue(400.0);
    slider.setColour(0, juce::Colours::crimson);
    addAndMakeVisible (&slider);
    slider.addListener(this);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{
}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
}

void AudioPluginAudioProcessorEditor::paintOverChildren(juce::Graphics& g) {
    this->patch_bay.drawCables(g);
}

void AudioPluginAudioProcessorEditor::resized()
{
    osc_waveform.setBounds(40, 30, 40, 40);

    filter_cutoff.setBounds(40, 70, 40, 40);
    filter_resonance.setBounds(80, 70, 40, 40);
    filter_character.setBounds(120, 70, 40, 40);
    filter_overdrive.setBounds(160, 70, 40, 40);

    point.setBounds(500, 500, 40, 40);
}

void AudioPluginAudioProcessorEditor::sliderValueChanged(juce::Slider* slider)
{
    this->processorRef.voice_params.osc_waveform = this->osc_waveform.getValue();

    this->processorRef.voice_params.filter_cutoff = this->filter_cutoff.getValue();
    this->processorRef.voice_params.filter_resonance = this->filter_resonance.getValue();
    this->processorRef.voice_params.filter_character = this->filter_character.getValue();
    this->processorRef.voice_params.filter_overdrive = this->filter_overdrive.getValue();
}

void AudioPluginAudioProcessorEditor::timerCallback() {
    this->repaint();
}