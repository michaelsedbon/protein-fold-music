#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "Look.h"

// The fold in 3D: helices as thick yellow ribbons, strands cyan, loops thin,
// disordered stretches magenta, and a red crosshair on the residue playing now.
class StructureView : public juce::Component, private juce::Timer
{
public:
    explicit StructureView (ProteinFoldMusicProcessor& p) : proc (p) { startTimerHz (30); }
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override { spin = ! spin; }

private:
    void timerCallback() override;
    void rebuildIfNeeded();

    ProteinFoldMusicProcessor& proc;
    const Protein* cached = nullptr;
    std::vector<float> centred;      // 3 per residue, centre of mass removed
    float radius = 1.0f;
    float yaw = 0.7f, pitch = 0.25f, startYaw = 0.0f, startPitch = 0.0f;
    bool spin = true;
};

// A barcode of the sequence with the playhead, as under the score in the web app.
class SequenceStrip : public juce::Component, private juce::Timer
{
public:
    explicit SequenceStrip (ProteinFoldMusicProcessor& p) : proc (p) { startTimerHz (30); }
    void paint (juce::Graphics&) override;
private:
    void timerCallback() override { repaint(); }
    ProteinFoldMusicProcessor& proc;
};

class ProteinFoldMusicEditor : public juce::AudioProcessorEditor
{
public:
    explicit ProteinFoldMusicEditor (ProteinFoldMusicProcessor&);
    ~ProteinFoldMusicEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using APVTS = juce::AudioProcessorValueTreeState;
    struct Row
    {
        juce::Component* control = nullptr;
        juce::Label* name = nullptr;
        juce::Label* value = nullptr;
        bool toggle = false;
    };
    void addSection (const juce::String& title);
    void addCombo (const juce::String& id, const juce::String& label);
    void addSlider (const juce::String& id, const juce::String& label);
    void addToggle (const juce::String& id, const juce::String& label);

    PfmLook look;
    ProteinFoldMusicProcessor& proc;
    StructureView view;
    SequenceStrip strip;

    juce::OwnedArray<juce::Component> owned;
    juce::OwnedArray<juce::Label> sections;
    std::vector<Row> rows;
    std::vector<std::pair<int, juce::Label*>> sectionAt;   // row index -> heading
    juce::OwnedArray<APVTS::ComboBoxAttachment> combos;
    juce::OwnedArray<APVTS::SliderAttachment> sliders;
    juce::OwnedArray<APVTS::ButtonAttachment> buttons;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ProteinFoldMusicEditor)
};
