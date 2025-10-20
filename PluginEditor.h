#pragma once

#include "PluginProcessor.h"
#include "PatchPoint.h"

//==============================================================================
class AudioPluginAudioProcessorEditor final : public juce::AudioProcessorEditor,
                                              private juce::Slider::Listener,
                                              private juce::Timer
{
public:
    explicit AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor&);
    ~AudioPluginAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
    void resized() override;

private:
    AudioPluginAudioProcessor& processorRef;

    void sliderValueChanged (juce::Slider* slider) override;

    void sliderSetup(juce::Slider& slider);

    juce::Slider osc_waveform;

    juce::Slider filter_cutoff;
    juce::Slider filter_resonance;
    juce::Slider filter_overdrive;
    juce::Slider filter_character;

    PatchBay patch_bay;
    PatchPoint point;

    void timerCallback() override;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPluginAudioProcessorEditor)
};
