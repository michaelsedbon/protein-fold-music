#include "Sequencer.h"
#include <algorithm>
#include <cmath>

namespace
{
    const std::vector<std::vector<int>> kScales = {
        { 0, 2, 4, 7, 9 }, { 0, 3, 5, 7, 10 }, { 0, 2, 4, 5, 7, 9, 11 },
        { 0, 2, 3, 5, 7, 8, 10 }, { 0, 2, 3, 5, 7, 9, 10 }, { 0, 2, 4, 6, 7, 9, 11 },
        { 0, 2, 3, 5, 7, 8, 11 }, { 0, 1, 4, 5, 7, 8, 10 }, { 0, 3, 5, 6, 7, 10 },
        { 0, 2, 3, 7, 8 }, { 0, 2, 4, 6, 8, 10 }, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 } };

    const char* kOrders[] = { "RKNDQEHPYWSTGAMCFLVI", "GASPVTCLINDQKEMHFRYW",
                              "LAGVESIKRDTPNQFYMHCW", "ACDEFGHIKLMNPQRSTVWY" };

    // the same small generator the web app uses, so a protein always sounds the same
    struct Rng
    {
        uint32_t a;
        explicit Rng (uint32_t seed) : a (seed) {}
        float next()
        {
            a = a + 0x6D2B79F5u;
            uint32_t t = a;
            t = (t ^ (t >> 15)) * (1u | t);
            t = (t + ((t ^ (t >> 7)) * (61u | t))) ^ t;
            return (float) ((t ^ (t >> 14)) & 0xFFFFFFFFu) / 4294967296.0f;
        }
    };

    uint32_t hashString (const std::string& s)
    {
        uint32_t h = 2166136261u;
        for (char c : s) h = (h ^ (uint32_t) (unsigned char) c) * 16777619u;
        return h;
    }
}

namespace Sequencer
{
const juce::StringArray& scaleNames()
{
    static juce::StringArray a { "Major pentatonic", "Minor pentatonic", "Major",
        "Natural minor", "Dorian", "Lydian", "Harmonic minor", "Phrygian dominant",
        "Blues", "Hirajoshi", "Whole tone", "Chromatic" };
    return a;
}

const juce::StringArray& orderNames()
{
    static juce::StringArray a { "Hydrophobicity (water-loving low)", "Size (small low)",
        "Abundance (common low)", "Alphabetical" };
    return a;
}

const juce::StringArray& rootNames()
{
    static juce::StringArray a { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
    return a;
}

Sequence build (const Protein& p, const Settings& s)
{
    Sequence out;
    out.residues = p.n;
    if (p.n <= 0) return out;

    const auto& iv = kScales[(size_t) juce::jlimit (0, (int) kScales.size() - 1, s.scale)];
    const int L = (int) iv.size();
    const char* ord = kOrders[juce::jlimit (0, 3, s.order)];

    int aaIndex[128];
    for (auto& v : aaIndex) v = 10;
    for (int k = 0; k < 20; ++k) aaIndex[(int) (unsigned char) ord[k]] = k;

    const int base = (L <= 6 ? 36 : 48) + s.root;
    int pitchOf[20];
    for (int k = 0; k < 20; ++k) pitchOf[k] = base + 12 * (k / L) + iv[(size_t) (k % L)];

    std::vector<std::vector<int>> partners;
    std::vector<int> counts;
    p.contacts (s.cutoff, s.separation, s.voices, partners, counts);

    Rng rng (hashString (p.id));
    out.startBeat.assign ((size_t) p.n + 1, 0.0);
    std::vector<double> offsets ((size_t) p.n, 0.0);

    double b = 0.0;
    for (int i = 0; i < p.n; ++i)
    {
        const bool disordered = p.plddt[(size_t) i] < 70.0f;
        const char ss = p.ss[(size_t) i];

        double len = 0.5;
        if (s.rhythm)
        {
            if (disordered)
            {
                static const double choices[] = { 0.5, 0.75, 1.0, 1.5 };
                len = choices[(int) (rng.next() * 4.0f) & 3];
            }
            else len = (ss == 'H' ? 0.5 : ss == 'E' ? 1.0 : 0.75);
        }
        const double off = (disordered && s.wander && i > 0) ? (double) (rng.next() - 0.5f) * 0.3 : 0.0;

        out.startBeat[(size_t) i] = b;
        offsets[(size_t) i] = b + off;

        const int key = aaIndex[(int) (unsigned char) p.seq[(size_t) i]];
        const int note = pitchOf[juce::jlimit (0, 19, key)];
        const float vel = (0.45f + 0.55f * std::min (1.0f, (float) counts[(size_t) i] / 8.0f))
                        * (0.55f + 0.45f * p.plddt[(size_t) i] / 100.0f);

        out.events.push_back ({ b + off, len * 0.95, note, vel, 0, i });

        for (int j : partners[(size_t) i])
        {
            int q = pitchOf[juce::jlimit (0, 19, aaIndex[(int) (unsigned char) p.seq[(size_t) j]])];
            if (q - 12 >= 43) q -= 12;
            out.events.push_back ({ b + off, len, q, vel * 0.55f, 1, i });
        }
        b += len;
    }
    out.startBeat[(size_t) p.n] = b;
    out.totalBeats = b;

    if (s.bass)
    {
        int fifth = 0;
        for (int x : iv) if (std::abs (x - 7) < std::abs (fifth - 7)) fifth = x;
        const int root = 36 + s.root;
        int i = 0;
        while (i < p.n)
        {
            const char ss = p.ss[(size_t) i];
            int j = i;
            while (j + 1 < p.n && p.ss[(size_t) (j + 1)] == ss) ++j;
            if (ss != 'C' && j - i >= 2 && p.plddt[(size_t) i] >= 70.0f)
                out.events.push_back ({ out.startBeat[(size_t) i],
                                        (out.startBeat[(size_t) (j + 1)] - out.startBeat[(size_t) i]) * 0.97,
                                        root + (ss == 'E' ? fifth : 0), 0.5f, 2, i });
            i = j + 1;
        }
    }

    if (s.drums)
    {
        double mean = 0.0;
        for (int i = 0; i < p.n; ++i) mean += counts[(size_t) i];
        mean /= (double) p.n;
        auto farContact = [&partners] (int i)
        {
            return ! partners[(size_t) i].empty() && std::abs (partners[(size_t) i][0] - i) >= 40;
        };
        for (int i = 0; i < p.n; ++i)
        {
            const char aa = p.seq[(size_t) i];
            const bool disordered = p.plddt[(size_t) i] < 70.0f;
            const float h = (float) ((((uint32_t) i * 2654435761u) % 1000u)) / 1000.0f;
            const double tb = offsets[(size_t) i];

            bool kick  = counts[(size_t) i] >= mean
                      && counts[(size_t) i] >= (i > 0 ? counts[(size_t) (i - 1)] : 0)
                      && counts[(size_t) i] >  (i < p.n - 1 ? counts[(size_t) (i + 1)] : 0);
            bool snare = i > 0 && p.ss[(size_t) i] != p.ss[(size_t) (i - 1)] && p.ss[(size_t) i] != 'C';
            bool clap  = farContact (i) && ! (i > 0 && farContact (i - 1));
            const bool open = (aa == 'G' || aa == 'P');
            if (disordered) { kick = snare = clap = false; }

            const float d = s.density;
            if (kick  && h < d * 1.6f) out.events.push_back ({ tb, 0.12, 36, 0.90f, 4, i });
            if (snare && h < d * 1.6f) out.events.push_back ({ tb, 0.12, 38, 0.75f, 4, i });
            if (clap  && h < d * 1.6f) out.events.push_back ({ tb, 0.12, 39, 0.60f, 4, i });
            if (open && ! disordered && h < d)
                out.events.push_back ({ tb, 0.12, 46, 0.45f, 4, i });
            else if (h < d * (disordered ? 0.45f : 1.0f))
                out.events.push_back ({ tb, 0.12, 42,
                    (disordered ? 0.18f : 0.28f + 0.3f * p.plddt[(size_t) i] / 100.0f) * (i % 2 ? 0.6f : 1.0f), 4, i });
        }
    }

    std::stable_sort (out.events.begin(), out.events.end(),
                      [] (const Event& x, const Event& y) { return x.beat < y.beat; });

    int lo = 127, hi = 0;
    for (const auto& e : out.events)
    {
        if (e.track == 4) continue;
        lo = std::min (lo, e.note); hi = std::max (hi, e.note);
    }
    out.lowestNote = std::max (0, lo - 1);
    out.highestNote = std::min (127, hi + 1);
    return out;
}
} // namespace Sequencer
