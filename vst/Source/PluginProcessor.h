#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "ProteinData.h"
#include "Sequencer.h"
#include "Synth.h"
#include <atomic>
#include <memory>

class ProteinFoldMusicProcessor : public juce::AudioProcessor,
                                  private juce::AudioProcessorValueTreeState::Listener,
                                  private juce::AsyncUpdater
{
public:
    ProteinFoldMusicProcessor();
    ~ProteinFoldMusicProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    using juce::AudioProcessor::processBlock;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Protein Fold Music"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return "Default"; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    ProteinLibrary library;                    // built before apvts: the layout needs it
    juce::AudioProcessorValueTreeState apvts;

    std::shared_ptr<const Sequence> currentSequence() const
    {
        const juce::SpinLock::ScopedLockType lock (sequenceLock);
        return sequence;
    }
    const Protein* currentProtein() const;
    int  playingResidue() const { return residueNow.load(); }
    double playingBeat() const { return beatNow.load(); }
    bool  hostIsPlaying() const { return playing.load(); }

private:
    void parameterChanged (const juce::String&, float) override;
    void handleAsyncUpdate() override;
    Settings readSettings() const;
    void rebuild();
    void emit (const Event& e, bool on, int sampleOffset, juce::MidiBuffer& midi);

    static juce::AudioProcessorValueTreeState::ParameterLayout makeLayout (const ProteinLibrary&);

    mutable juce::SpinLock sequenceLock;
    std::shared_ptr<const Sequence> sequence;
    Settings built;
    std::atomic<bool> dirty { true };

    SynthEngine synth;
    double sampleRate = 44100.0;
    double lastBeat = -1.0;
    bool   wasPlaying = false;

    struct Sounding { int note; int track; double endBeat; };
    std::vector<Sounding> sounding;

    std::atomic<int>    residueNow { -1 };
    std::atomic<double> beatNow { 0.0 };
    std::atomic<bool>   playing { false };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ProteinFoldMusicProcessor)
};
