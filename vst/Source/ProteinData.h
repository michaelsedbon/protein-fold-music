#pragma once
#include <juce_core/juce_core.h>
#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>

// One AlphaFold model, unpacked from the embedded binary, with the same
// secondary-structure call and contact rule the web app uses.
struct Protein
{
    std::string id, name, org, cls, note;
    int n = 0;
    std::string seq;                 // one letter per residue
    std::vector<float> plddt;        // 0..100
    std::vector<float> ca, cb;       // 3 floats per residue, in angstroms
    std::vector<char>  ss;           // 'H' helix, 'E' strand, 'C' coil

    float dist (const std::vector<float>& A, int i, int j) const noexcept
    {
        const float x = A[(size_t) i * 3]     - A[(size_t) j * 3];
        const float y = A[(size_t) i * 3 + 1] - A[(size_t) j * 3 + 1];
        const float z = A[(size_t) i * 3 + 2] - A[(size_t) j * 3 + 2];
        return std::sqrt (x * x + y * y + z * z);
    }

    void computeSecondary();
    // Residues in contact with i, nearest first, at most maxPartners of them.
    void contacts (float cutoff, int minSeparation, int maxPartners,
                   std::vector<std::vector<int>>& partners,
                   std::vector<int>& counts) const;
};

struct ProteinLibrary
{
    std::vector<Protein> proteins;
    void loadEmbedded();
    int indexOf (const std::string& id) const;
};
