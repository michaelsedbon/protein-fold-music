# Protein shape atlas across seven lineages (scaled up)

## What was done

- **Sample.** 2,788 reviewed UniProt proteins, 80 to 400 residues, from 48 species and 892 Pfam families, with up to three members of a family per lineage: Bacteria 430, Archaea 430, Plants 407, Fungi 430, Insects 430, Vertebrates 401, Other animals 260. Only confident AlphaFold models were kept (mean pLDDT 70 or more, at most 25% of residues under 50). "Other animals" is smaller because fewer reviewed candidates were available.
- **Shape comparison.** Foldseek 11 in TM-align mode, each structure against its 200 best candidates (10.3% of all pairs). Pairs outside the shortlist keep a capped fast-mode score, which never reaches the 0.5 threshold.
- **Check of the shortlist.** On the 663 structures aligned exhaustively in the first atlas, the shortlist contains 1954 of 3743 pairs at TM 0.5 or more (52%) and 867 of 1163 at 0.6 or more (75%); where both exist r = 0.997.
- **Shape groups.** Average-linkage clustering on TM-score normalised by the longer chain, cut at 0.5.
- **Lineage test.** One unit is one family in one lineage. For each shape group built by three or more families: Fisher exact test of its most common lineage against all units, Benjamini-Hochberg correction.
- **Family range, composition, map.** As in the first atlas: UniProt-wide Pfam counts with a 95% threshold; centred log-ratio composition distance within helix and sheet class; 3D t-SNE (trustworthiness 0.87).

## Results

### Are some folds specific to one lineage?

Clustering gives 943 shape groups, 364 of them single proteins. 30 groups are built by three or more families. 0 of these are enriched in one lineage at q < 0.05, and 1 contains families from one lineage only, or from animals only.

No group passes q < 0.05.

Groups whose families all come from one lineage, or all from animals (largest first):

| proteins | families | mix | example |
|---|---|---|---|
| 6 | 3 | 2 Insects, 1 Other animals | Ecdysteroid-regulated 16 kDa protein |

| lineage | proteins | families | look-alike in another lineage (TM>=0.5) | family confined to own lineage | confined and no look-alike elsewhere |
|---|---|---|---|---|---|
| Bacteria | 430 | 166 | 63% | 137 | 69 |
| Archaea | 430 | 161 | 67% | 26 | 17 |
| Plants | 407 | 166 | 70% | 38 | 17 |
| Fungi | 430 | 184 | 61% | 30 | 25 |
| Insects | 430 | 199 | 63% | 94 | 76 |
| Vertebrates | 401 | 174 | 52% | 119 | 89 |
| Other animals | 260 | 138 | 74% | 39 | 30 |

The 25 confined-family proteins with the weakest match in other lineages:

| lineage | protein | organism | best_TM_elsewhere | family |
|---|---|---|---|---|
| Vertebrates | P2X purinoceptor 4a | Danio rerio | 0.24 | PF00864: 97.3% of 8,296 UniProt sequences are from animals. |
| Insects | Early boundary activity protein 2 | Drosophila melanogaster | 0.26 | PF10523: 99.7% of 10,334 UniProt sequences are from animals. |
| Fungi | Mitochondrial distribution and morphology protein 12 | Cryptococcus deneoformans | 0.26 | PF26544: 99.3% of 1,502 UniProt sequences are from fungi. |
| Bacteria | Functional amyloid subunit FapC | Pseudomonas aeruginosa | 0.26 | PF27129: 100.0% of 1,314 UniProt sequences are from bacteria. |
| Insects | Lachesin | Drosophila melanogaster | 0.26 | PF07679: 99.7% of 242,615 UniProt sequences are from animals. |
| Vertebrates | Neuronal growth regulator 1 | Gallus gallus | 0.27 | PF07679: 99.7% of 242,615 UniProt sequences are from animals. |
| Vertebrates | Leukocyte cell-derived chemotaxin 1 | Bos taurus | 0.27 | PF04089: 100.0% of 8,372 UniProt sequences are from animals. |
| Insects | Homeobox protein extradenticle | Anopheles gambiae | 0.27 | PF03792: 99.9% of 6,546 UniProt sequences are from animals. |
| Vertebrates | Limbic system-associated membrane protein | Homo sapiens | 0.27 | PF07679: 99.7% of 242,615 UniProt sequences are from animals. |
| Other animals | Univin | Strongylocentrotus purpuratus | 0.27 | PF00019: 100.0% of 35,191 UniProt sequences are from animals. |
| Insects | Troponin T, skeletal muscle | Drosophila melanogaster | 0.28 | PF00992: 99.9% of 14,497 UniProt sequences are from animals. |
| Bacteria | Flagellar P-ring protein | Caulobacter vibrioides | 0.28 | PF02119: 99.7% of 7,551 UniProt sequences are from bacteria. |
| Vertebrates | SH3 and cysteine-rich domain-containing protein 3 | Xenopus tropicalis | 0.28 | PF16664: 100.0% of 2,421 UniProt sequences are from vertebrates. |
| Bacteria | Outer membrane porin F | Pseudomonas aeruginosa | 0.28 | PF00691: 99.8% of 92,045 UniProt sequences are from bacteria. |
| Bacteria | Flagellar motor switch protein FliM | Caulobacter vibrioides | 0.29 | PF02154: 99.9% of 8,046 UniProt sequences are from bacteria. |
| Other animals | Protein dbl-1 | Caenorhabditis elegans | 0.29 | PF00019: 100.0% of 35,191 UniProt sequences are from animals. |
| Vertebrates | Kazal-type serine protease inhibitor domain-containing protein 1 | Mus musculus | 0.29 | PF07679: 99.7% of 242,615 UniProt sequences are from animals. |
| Vertebrates | SH3 and cysteine-rich domain-containing protein 3 | Danio rerio | 0.29 | PF16664: 100.0% of 2,421 UniProt sequences are from vertebrates. |
| Insects | Homeobox protein extradenticle | Drosophila melanogaster | 0.29 | PF03792: 99.9% of 6,546 UniProt sequences are from animals. |
| Bacteria | Flagellar P-ring protein | Helicobacter pylori | 0.29 | PF02119: 99.7% of 7,551 UniProt sequences are from bacteria. |
| Vertebrates | CXADR-like membrane protein | Xenopus tropicalis | 0.29 | PF13927: 99.5% of 217,418 UniProt sequences are from animals. |
| Insects | Protein Wnt-1 | Bombyx mori | 0.29 | PF00110: 100.0% of 27,643 UniProt sequences are from animals. |
| Vertebrates | P2X purinoceptor 4 | Bos taurus | 0.29 | PF00864: 97.3% of 8,296 UniProt sequences are from animals. |
| Other animals | C-type lectin domain-containing protein 38 | Caenorhabditis elegans | 0.29 | PF00059: 98.4% of 111,294 UniProt sequences are from animals. |
| Vertebrates | Calponin-1 | Gallus gallus | 0.29 | PF00402: 99.6% of 8,235 UniProt sequences are from animals. |

### Composition outliers

33 of 2,788 sampled proteins score 3 or more.

| lineage | protein | organism | score | note |
|---|---|---|---|---|
| Fungi | Large ribosomal subunit protein eL37B | Saccharomyces cerevisiae | 5.06 | Unusual for a helix and sheet protein (score 5.1): rich in Cys, His, Arg; poor in Glu, Ile, Asp. |
| Fungi | Large ribosomal subunit protein eL37 | Candida albicans | 4.72 | Unusual for a helix and sheet protein (score 4.7): rich in Cys, His, Arg; poor in Glu, Ile, Asp. |
| Plants | Bowman-Birk type proteinase inhibitor D-II | Glycine max | 4.2 | Unusual for a mostly sheet protein (score 4.2): rich in Cys, Ser, Asp; poor in Val, Ala, Gly. |
| Insects | NADH-ubiquinone oxidoreductase chain 2 | Aedes aegypti | 4.18 | Unusual for a mostly helix protein (score 4.2): rich in Met, Asn, Trp; poor in Asp, Arg, Val. |
| Bacteria | Flagellin FljN | Caulobacter vibrioides | 4.08 | Unusual for a mostly helix protein (score 4.1): rich in Thr, Asn, Ala; poor in Pro, Tyr, Cys. |
| Bacteria | Flagellin FljO | Caulobacter vibrioides | 4.02 | Unusual for a mostly helix protein (score 4.0): rich in Thr, Ser, Ala; poor in Pro, Tyr, Cys. |
| Archaea | Lycopene beta-cyclase | Halobacterium salinarum | 3.9 | Unusual for a mostly helix protein (score 3.9): rich in Trp, Ala; poor in Lys, His, Asn. |
| Bacteria | DNA-binding protein HupB | Mycobacterium tuberculosis | 3.87 | Unusual for a helix and sheet protein (score 3.9): rich in Ala, Lys, Thr; poor in Tyr, Cys, Trp. |
| Insects | NADH-ubiquinone oxidoreductase chain 4L | Aedes aegypti | 3.76 | Unusual for a mostly helix protein (score 3.8): rich in Met, Cys, Phe; poor in Ala, Pro, Lys. |
| Archaea | 2-phospho-L-lactate guanylyltransferase | Halobacterium salinarum | 3.74 | Unusual for a helix and sheet protein (score 3.7): rich in Ala, Val, Asp; poor in Gln, Lys, Cys. |
| Insects | Tropomyosin-2 | Bombyx mori | 3.65 | Unusual for a mostly helix protein (score 3.6): rich in Glu, Lys, Ala; poor in Pro, His, Trp. |
| Insects | Tropomyosin-1 | Bombyx mori | 3.61 | Unusual for a mostly helix protein (score 3.6): rich in Glu, Lys, Gln; poor in Pro, His, Trp. |

### Family trees

| family | members | columns | ancestors | oldest | root_confidence | mean_ancestor_confidence | mean_dropped |
|---|---|---|---|---|---|---|---|
| Opsins, the light sensors of animals | 26 | 488 | 25 | Bilateria | 0.648 | 0.867 | 4.1 |
| Microbial rhodopsins | 26 | 391 | 25 | all cellular life | 0.602 | 0.797 | 8.9 |
| Globins, the oxygen carriers | 25 | 190 | 24 | Eukaryota | 0.514 | 0.795 | 5.6 |
| Insulin and its relatives | 20 | 254 | 19 | Eumetazoa | 0.583 | 0.748 | 8.4 |
| Lysozyme C and alpha-lactalbumin | 26 | 226 | 25 | Eukaryota | 0.727 | 0.899 | 6.0 |
| Cytochrome c | 26 | 145 | 25 | all cellular life | 0.564 | 0.893 | 2.0 |
| Copper-zinc superoxide dismutase | 26 | 206 | 25 | all life | 0.717 | 0.881 | 1.6 |
| Fluorescent proteins | 13 | 289 | 12 | Cnidaria | 0.638 | 0.885 | 2.4 |
| Beta and gamma crystallins of the eye lens | 26 | 291 | 25 | all cellular life | 0.619 | 0.907 | 0.6 |
| Ras-like small GTPases | 26 | 293 | 25 | Eukaryota | 0.634 | 0.814 | 5.5 |
| Thioredoxins | 26 | 143 | 25 | all cellular life | 0.725 | 0.849 | 2.0 |
| Trypsin-like proteases | 26 | 404 | 25 | all cellular life | 0.499 | 0.775 | 9.2 |
| Fatty-acid-binding proteins | 26 | 149 | 25 | Bilateria | 0.804 | 0.885 | 0.6 |
| Ferritins, the iron stores | 26 | 224 | 25 | all cellular life | 0.446 | 0.79 | 1.7 |
| Aquaporins, the water channels | 26 | 416 | 25 | all cellular life | 0.626 | 0.748 | 10.0 |
| Calmodulin and troponin C | 26 | 176 | 25 | Eukaryota | 0.675 | 0.961 | 0.8 |

Trees: MAFFT alignment, IQ-TREE 3 with LG+G4, marginal ancestral states at every internal node, midpoint rooting. The oldest ancestor sits on the rooting branch and takes the average of its two neighbours' state probabilities. An ancestor has a residue at a column when at least half of its descendants do. For playback, each ancestor borrows the coordinates of its closest living descendant; "mean_dropped" is the number of inferred residues with no counterpart in that structure.

## Limits

- The shortlist misses some weak look-alikes, so "no look-alike elsewhere" is less strict a claim than in the exhaustive first atlas.
- The confidence filter under-represents disordered and young eukaryote proteins.
- UniProt is bacteria-heavy and unevenly sampled; small families can look confined by chance.
- Pfam families are defined by sequence; shape groups by structure. A "lineage-only shape group" still rests on the proteins sampled.
- Midpoint rooting is approximate, and ancestral sequences are point estimates; confidence per node is in the app.
- Helix and strand content come from a C-alpha geometry rule, not DSSP. Viruses are absent.
