#pragma once
#include "ProteinData.h"
#include <vector>
#include <cmath>

// The same mapping the web app uses: each residue is a note, residues that
// touch in the fold sound together, and the secondary structure sets the rhythm.
struct Event
{
    double beat = 0.0;     // where it starts, in beats from the top
    double length = 0.0;   // in beats
    int    note = 60;      // MIDI note
    float  velocity = 0.8f;
    int    track = 0;      // 0 melody, 1 chords, 2 bass, 4 drums
    int    residue = 0;
};

struct Settings
{
    int   proteinIndex = 0;
    int   scale = 0;       // index into Sequencer::scaleNames()
    int   root = 0;        // 0 = C
    int   order = 0;       // index into Sequencer::orderNames()
    float cutoff = 8.0f;   // contact distance in angstroms
    int   separation = 6;  // skip neighbours this close in the chain
    int   voices = 3;      // notes per chord
    bool  rhythm = true;
    bool  bass = true;
    bool  wander = true;
    bool  drums = false;
    float density = 1.0f;

    bool affectsNotes (const Settings& o) const
    {
        return proteinIndex != o.proteinIndex || scale != o.scale || root != o.root
            || order != o.order || separation != o.separation
            || voices != o.voices || rhythm != o.rhythm || bass != o.bass
            || wander != o.wander || drums != o.drums
            || std::abs (cutoff - o.cutoff) > 1.0e-6f
            || std::abs (density - o.density) > 1.0e-6f;
    }
};

struct Sequence
{
    std::vector<Event> events;       // sorted by beat
    std::vector<double> startBeat;   // one per residue, plus the end
    double totalBeats = 0.0;
    int residues = 0;
    int lowestNote = 48, highestNote = 72;
};

namespace Sequencer
{
    const juce::StringArray& scaleNames();
    const juce::StringArray& orderNames();
    const juce::StringArray& rootNames();
    Sequence build (const Protein& p, const Settings& s);
}
