#include "ProteinData.h"
#include "BinaryData.h"
#include <algorithm>
#include <cstring>

void Protein::computeSecondary()
{
    ss.assign ((size_t) n, 'C');
    auto helical = [this] (int i)
    {
        return i >= 0 && i + 4 < n
            && dist (ca, i, i + 2) < 5.9f
            && dist (ca, i, i + 3) < 5.8f
            && dist (ca, i, i + 4) < 6.8f;
    };
    for (int i = 0; i + 4 < n; ++i)
        if (helical (i) && (helical (i + 1) || helical (i - 1)))
            for (int k = i; k <= i + 4; ++k)
                ss[(size_t) k] = 'H';

    auto near = [this] (int a, int b)
    {
        return a >= 0 && b >= 0 && a < n && b < n && dist (ca, a, b) < 5.9f;
    };
    std::vector<char> sheet ((size_t) n, 0);
    for (int i = 1; i < n - 1; ++i)
    {
        if (dist (ca, i - 1, i + 1) < 5.9f) continue;
        for (int j = 0; j < n; ++j)
        {
            if (std::abs (i - j) < 3 || dist (ca, i, j) > 5.6f) continue;
            const bool a = near (i - 1, j + 1) && near (i + 1, j - 1);
            const bool b = near (i - 1, j - 1) && near (i + 1, j + 1);
            const bool c = near (i - 1, j + 1) && dist (ca, i + 1, j - 1) < 6.6f;
            if (a || b || c) { sheet[(size_t) (i - 1)] = sheet[(size_t) i] = sheet[(size_t) (i + 1)] = 1; break; }
        }
    }
    for (int i = 0; i < n; ++i)
        if (sheet[(size_t) i] && ss[(size_t) i] != 'H')
            ss[(size_t) i] = 'E';
}

void Protein::contacts (float cutoff, int minSeparation, int maxPartners,
                        std::vector<std::vector<int>>& partners,
                        std::vector<int>& counts) const
{
    partners.assign ((size_t) n, {});
    counts.assign ((size_t) n, 0);
    std::vector<std::pair<float, int>> found;
    for (int i = 0; i < n; ++i)
    {
        found.clear();
        for (int j = 0; j < n; ++j)
        {
            if (std::abs (i - j) < minSeparation) continue;
            const float d = dist (cb, i, j);
            if (d < cutoff) found.push_back ({ d, j });
        }
        std::sort (found.begin(), found.end(),
                   [] (const auto& a, const auto& b) { return a.first < b.first; });
        counts[(size_t) i] = (int) found.size();
        const int take = std::min ((int) found.size(), std::max (0, maxPartners));
        for (int k = 0; k < take; ++k)
            partners[(size_t) i].push_back (found[(size_t) k].second);
    }
}

namespace
{
    struct Reader
    {
        const uint8_t* p; const uint8_t* end;
        bool ok = true;
        bool has (size_t k) { if ((size_t) (end - p) < k) { ok = false; return false; } return true; }
        uint16_t u16() { if (! has (2)) return 0; const uint16_t v = (uint16_t) (p[0] | (p[1] << 8)); p += 2; return v; }
        uint32_t u32() { if (! has (4)) return 0;
            const uint32_t v = (uint32_t) p[0] | ((uint32_t) p[1] << 8) | ((uint32_t) p[2] << 16) | ((uint32_t) p[3] << 24);
            p += 4; return v; }
        int16_t  s16() { if (! has (2)) return 0; const int16_t v = (int16_t) (uint16_t) (p[0] | (p[1] << 8)); p += 2; return v; }
        std::string str() { const int len = (int) u16(); if (! has ((size_t) len)) return {}; std::string s ((const char*) p, (size_t) len); p += len; return s; }
    };
}

void ProteinLibrary::loadEmbedded()
{
    proteins.clear();
    int size = 0;
    const char* raw = BinaryData::getNamedResource ("proteins_bin", size);
    if (raw == nullptr || size < 8) return;

    Reader r { (const uint8_t*) raw, (const uint8_t*) raw + size };
    if (std::memcmp (r.p, "PFM1", 4) != 0) return;
    r.p += 4;
    const uint32_t count = r.u32();
    proteins.reserve (count);

    for (uint32_t k = 0; k < count && r.ok; ++k)
    {
        Protein pr;
        pr.id = r.str(); pr.name = r.str(); pr.org = r.str(); pr.cls = r.str(); pr.note = r.str();
        pr.n = (int) r.u16();
        const size_t n = (size_t) pr.n;
        if (! r.has (n * 2 + n * 12)) break;

        pr.seq.assign ((const char*) r.p, n); r.p += n;
        pr.plddt.resize (n);
        for (size_t i = 0; i < n; ++i) pr.plddt[i] = (float) r.p[i];
        r.p += n;

        auto coords = [&r, n] (std::vector<float>& dst)
        {
            dst.resize (n * 3);
            for (size_t i = 0; i < n * 3; ++i) dst[i] = (float) r.s16() / 10.0f;
        };
        coords (pr.ca);
        coords (pr.cb);
        pr.computeSecondary();
        proteins.push_back (std::move (pr));
    }
}

int ProteinLibrary::indexOf (const std::string& id) const
{
    for (size_t i = 0; i < proteins.size(); ++i)
        if (proteins[i].id == id) return (int) i;
    return -1;
}
