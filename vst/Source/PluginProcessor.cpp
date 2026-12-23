#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <algorithm>

namespace ids
{
    const juce::String protein { "protein" }, scale { "scale" }, root { "root" }, order { "order" };
    const juce::String cutoff { "cutoff" }, separation { "separation" }, voices { "voices" };
    const juce::String rhythm { "rhythm" }, bass { "bass" }, wander { "wander" };
    const juce::String drums { "drums" }, density { "density" };
    const juce::String loopOn { "loopOn" }, loopStart { "loopStart" }, loopEnd { "loopEnd" };
    const juce::String gain { "gain" }, sendMidi { "sendMidi" }, silent { "silent" };
}

juce::AudioProcessorValueTreeState::ParameterLayout
ProteinFoldMusicProcessor::makeLayout (const ProteinLibrary& lib)
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout layout;

    StringArray names;
    for (const auto& p : lib.proteins) names.add (String (p.name) + " \xc2\xb7 " + String (p.org));
    if (names.isEmpty()) names.add ("No proteins");

    int rhodopsin = lib.indexOf ("P08100");
    if (rhodopsin < 0) rhodopsin = 0;

    layout.add (std::make_unique<AudioParameterChoice> (ParameterID { ids::protein, 1 }, "Protein", names, rhodopsin));
    layout.add (std::make_unique<AudioParameterChoice> (ParameterID { ids::scale, 1 }, "Scale", Sequencer::scaleNames(), 0));
    layout.add (std::make_unique<AudioParameterChoice> (ParameterID { ids::root, 1 }, "Root", Sequencer::rootNames(), 0));
    layout.add (std::make_unique<AudioParameterChoice> (ParameterID { ids::order, 1 }, "Order amino acids by", Sequencer::orderNames(), 0));
    layout.add (std::make_unique<AudioParameterFloat>  (ParameterID { ids::cutoff, 1 }, "Contact distance",
                                                        NormalisableRange<float> (4.0f, 12.0f, 0.5f), 8.0f));
    layout.add (std::make_unique<AudioParameterInt>    (ParameterID { ids::separation, 1 }, "Skip chain neighbours", 2, 16, 6));
    layout.add (std::make_unique<AudioParameterInt>    (ParameterID { ids::voices, 1 }, "Chord size", 0, 5, 3));
    layout.add (std::make_unique<AudioParameterBool>   (ParameterID { ids::rhythm, 1 }, "Rhythm from structure", true));
    layout.add (std::make_unique<AudioParameterBool>   (ParameterID { ids::bass, 1 }, "Bass on helices and strands", true));
    layout.add (std::make_unique<AudioParameterBool>   (ParameterID { ids::wander, 1 }, "Disordered regions drift", true));
    layout.add (std::make_unique<AudioParameterBool>   (ParameterID { ids::drums, 1 }, "Drums from the fold", false));
    layout.add (std::make_unique<AudioParameterFloat>  (ParameterID { ids::density, 1 }, "Drum density",
                                                        NormalisableRange<float> (0.1f, 1.0f, 0.01f), 1.0f));
    layout.add (std::make_unique<AudioParameterBool>   (ParameterID { ids::loopOn, 1 }, "Loop a segment", false));
    layout.add (std::make_unique<AudioParameterFloat>  (ParameterID { ids::loopStart, 1 }, "Loop start",
                                                        NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.0f));
    layout.add (std::make_unique<AudioParameterFloat>  (ParameterID { ids::loopEnd, 1 }, "Loop end",
                                                        NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.25f));
    layout.add (std::make_unique<AudioParameterFloat>  (ParameterID { ids::gain, 1 }, "Output",
                                                        NormalisableRange<float> (0.0f, 1.5f, 0.001f), 0.7f));
    layout.add (std::make_unique<AudioParameterBool>   (ParameterID { ids::sendMidi, 1 }, "Send MIDI out", true));
    layout.add (std::make_unique<AudioParameterBool>   (ParameterID { ids::silent, 1 }, "Mute the built-in synth", false));
    return layout;
}

ProteinFoldMusicProcessor::ProteinFoldMusicProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "state", [this]
             { library.loadEmbedded(); return makeLayout (library); }())
{
    for (auto* id : { &ids::protein, &ids::scale, &ids::root, &ids::order, &ids::cutoff,
                      &ids::separation, &ids::voices, &ids::rhythm, &ids::bass,
                      &ids::wander, &ids::drums, &ids::density })
        apvts.addParameterListener (*id, this);

    rebuild();
}

ProteinFoldMusicProcessor::~ProteinFoldMusicProcessor()
{
    for (auto* id : { &ids::protein, &ids::scale, &ids::root, &ids::order, &ids::cutoff,
                      &ids::separation, &ids::voices, &ids::rhythm, &ids::bass,
                      &ids::wander, &ids::drums, &ids::density })
        apvts.removeParameterListener (*id, this);
}

Settings ProteinFoldMusicProcessor::readSettings() const
{
    Settings s;
    auto get = [this] (const juce::String& id) { return apvts.getRawParameterValue (id)->load(); };
    s.proteinIndex = (int) get (ids::protein);
    s.scale        = (int) get (ids::scale);
    s.root         = (int) get (ids::root);
    s.order        = (int) get (ids::order);
    s.cutoff       = get (ids::cutoff);
    s.separation   = (int) get (ids::separation);
    s.voices       = (int) get (ids::voices);
    s.rhythm       = get (ids::rhythm) > 0.5f;
    s.bass         = get (ids::bass) > 0.5f;
    s.wander       = get (ids::wander) > 0.5f;
    s.drums        = get (ids::drums) > 0.5f;
    s.density      = get (ids::density);
    return s;
}

const Protein* ProteinFoldMusicProcessor::currentProtein() const
{
    if (library.proteins.empty()) return nullptr;
    const int i = juce::jlimit (0, (int) library.proteins.size() - 1,
                                (int) apvts.getRawParameterValue (ids::protein)->load());
    return &library.proteins[(size_t) i];
}

void ProteinFoldMusicProcessor::rebuild()
{
    if (library.proteins.empty()) return;
    const Settings s = readSettings();
    const int i = juce::jlimit (0, (int) library.proteins.size() - 1, s.proteinIndex);
    auto built2 = std::make_shared<const Sequence> (Sequencer::build (library.proteins[(size_t) i], s));
    {
        const juce::SpinLock::ScopedLockType lock (sequenceLock);
        sequence = built2;
        built = s;
    }
}

void ProteinFoldMusicProcessor::parameterChanged (const juce::String&, float)
{
    dirty.store (true);
    triggerAsyncUpdate();
}

void ProteinFoldMusicProcessor::handleAsyncUpdate()
{
    if (dirty.exchange (false)) rebuild();
}

void ProteinFoldMusicProcessor::prepareToPlay (double sr, int samplesPerBlock)
{
    sampleRate = sr;
    synth.prepare (sr, samplesPerBlock);
    synth.setDelayBeats (0.75, 120.0);
    sounding.clear();
    lastBeat = -1.0;
}

bool ProteinFoldMusicProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::stereo() || out == juce::AudioChannelSet::mono();
}

void ProteinFoldMusicProcessor::emit (const Event& e, bool on, int sampleOffset, juce::MidiBuffer& midi)
{
    const int channel = e.track == 4 ? 10 : juce::jlimit (1, 16, e.track + 1);
    if (on) midi.addEvent (juce::MidiMessage::noteOn  (channel, e.note, e.velocity), sampleOffset);
    else    midi.addEvent (juce::MidiMessage::noteOff (channel, e.note), sampleOffset);
}

void ProteinFoldMusicProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    midi.clear();

    auto seq = currentSequence();
    const int numSamples = buffer.getNumSamples();
    const bool wantMidi = apvts.getRawParameterValue (ids::sendMidi)->load() > 0.5f;
    const bool mute     = apvts.getRawParameterValue (ids::silent)->load() > 0.5f;
    const float gain    = apvts.getRawParameterValue (ids::gain)->load();

    double bpm = 120.0, ppq = 0.0;
    bool isPlaying = false;
    if (auto* ph = getPlayHead())
    {
        if (auto pos = ph->getPosition())
        {
            if (auto t = pos->getBpm())           bpm = *t;
            if (auto q = pos->getPpqPosition())   ppq = *q;
            isPlaying = pos->getIsPlaying();
        }
    }
    playing.store (isPlaying);
    synth.setDelayBeats (0.75, bpm);

    if (seq == nullptr || seq->events.empty() || seq->totalBeats <= 0.0)
    {
        if (! mute) synth.render (buffer, 0, numSamples, gain);
        return;
    }

    // where in the sequence this block sits, following the host
    double loopA = 0.0, loopB = seq->totalBeats;
    if (apvts.getRawParameterValue (ids::loopOn)->load() > 0.5f)
    {
        const double a = apvts.getRawParameterValue (ids::loopStart)->load() * seq->totalBeats;
        const double b = apvts.getRawParameterValue (ids::loopEnd)->load()   * seq->totalBeats;
        loopA = juce::jmin (a, b);
        loopB = juce::jmax (a, b);
        if (loopB - loopA < 0.25) loopB = juce::jmin (seq->totalBeats, loopA + 0.25);
    }
    const double span = juce::jmax (0.25, loopB - loopA);
    auto wrap = [loopA, span] (double beat)
    {
        double x = std::fmod (beat - loopA, span);
        if (x < 0.0) x += span;
        return loopA + x;
    };

    if (! isPlaying)
    {
        if (wasPlaying)
        {
            for (const auto& s : sounding) { Event e; e.note = s.note; e.track = s.track; emit (e, false, 0, midi); }
            sounding.clear();
            synth.allNotesOff();
        }
        wasPlaying = false;
        beatNow.store (wrap (ppq));
        if (! mute) synth.render (buffer, 0, numSamples, gain);
        return;
    }

    const double beatsPerSample = bpm / (60.0 * sampleRate);
    double cursor = wrap (ppq);
    if (! wasPlaying) { sounding.clear(); synth.allNotesOff(); }
    wasPlaying = true;

    const double blockBeats = numSamples * beatsPerSample;
    double done = 0.0;

    while (done < blockBeats - 1e-12)
    {
        const double segment = juce::jmin (blockBeats - done, juce::jmax (1e-9, loopB - cursor));
        const double from = cursor, to = cursor + segment;

        // notes whose time is up inside this slice
        for (int k = (int) sounding.size(); --k >= 0;)
        {
            const double endB = sounding[(size_t) k].endBeat;
            if (endB > from && endB <= to)
            {
                const int at = juce::jlimit (0, numSamples - 1, (int) ((done + (endB - from)) / beatsPerSample));
                Event e; e.note = sounding[(size_t) k].note; e.track = sounding[(size_t) k].track;
                if (wantMidi) emit (e, false, at, midi);
                synth.noteOff (e.note, e.track);
                sounding.erase (sounding.begin() + k);
            }
        }

        // notes that begin inside this slice
        auto it = std::lower_bound (seq->events.begin(), seq->events.end(), from,
                                    [] (const Event& e, double v) { return e.beat < v; });
        for (; it != seq->events.end() && it->beat < to; ++it)
        {
            const int at = juce::jlimit (0, numSamples - 1, (int) ((done + (it->beat - from)) / beatsPerSample));
            if (wantMidi) emit (*it, true, at, midi);
            if (! mute) synth.noteOn (it->note, it->velocity, it->track, it->residue);
            if (it->track != 4)
            {
                double endB = it->beat + juce::jmax (0.05, it->length);
                if (endB > loopB) endB = loopB - 1e-4;
                sounding.push_back ({ it->note, it->track, endB });
            }
            residueNow.store (it->residue);
        }

        done += segment;
        cursor = to;
        if (cursor >= loopB - 1e-9)
        {
            cursor = loopA;
            // anything still held at the seam is released, so a loop never smears
            for (const auto& snd : sounding)
            {
                Event e; e.note = snd.note; e.track = snd.track;
                const int at = juce::jlimit (0, numSamples - 1, (int) (done / beatsPerSample));
                if (wantMidi) emit (e, false, at, midi);
                synth.noteOff (e.note, e.track);
            }
            sounding.clear();
        }
    }
    beatNow.store (cursor);
    lastBeat = cursor;

    if (! mute) synth.render (buffer, 0, numSamples, gain);
}

juce::AudioProcessorEditor* ProteinFoldMusicProcessor::createEditor()
{
    return new ProteinFoldMusicEditor (*this);
}

void ProteinFoldMusicProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, dest);
}

void ProteinFoldMusicProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
    rebuild();
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ProteinFoldMusicProcessor();
}
