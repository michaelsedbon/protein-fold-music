#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class StructureView : public juce::Component, private juce::Timer
{
public:
    explicit StructureView (ProteinFoldMusicProcessor& p) : proc (p) { startTimerHz (30); }
    void paint (juce::Graphics& g) override;
private:
    void timerCallback() override { repaint(); }
    ProteinFoldMusicProcessor& proc;
};

class ProteinFoldMusicEditor : public juce::AudioProcessorEditor
{
public:
    explicit ProteinFoldMusicEditor (ProteinFoldMusicProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using APVTS = juce::AudioProcessorValueTreeState;
    void addCombo (const juce::String& id, const juce::String& label);
    void addSlider (const juce::String& id, const juce::String& label);
    void addToggle (const juce::String& id, const juce::String& label);

    ProteinFoldMusicProcessor& proc;
    StructureView view;

    juce::OwnedArray<juce::Component> controls;
    juce::OwnedArray<juce::Label> labels;
    juce::OwnedArray<APVTS::ComboBoxAttachment> comboAttachments;
    juce::OwnedArray<APVTS::SliderAttachment> sliderAttachments;
    juce::OwnedArray<APVTS::ButtonAttachment> buttonAttachments;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ProteinFoldMusicEditor)
};
