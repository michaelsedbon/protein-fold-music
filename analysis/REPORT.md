# Protein shape atlas across seven lineages (broad sample plus 44 densely sampled folds)

## What was done

- **Sample.** 6,550 reviewed UniProt proteins, 80 to 400 residues, from 992 species and 1,336 Pfam families, in a broad sample (up to three members of a family per lineage) plus a dense sample of 44 common CATH topologies (up to 95 members each, as many lineages as have reviewed entries); per lineage: Bacteria 1557, Archaea 801, Plants 848, Fungi 1021, Insects 775, Vertebrates 949, Other animals 599. Only confident AlphaFold models were kept (mean pLDDT 70 or more, at most 25% of residues under 50). "Other animals" is smaller because fewer reviewed candidates were available.
- **Shape comparison.** Foldseek 11 in TM-align mode, each structure against its 200 best candidates (3.8% of all pairs). Pairs outside the shortlist keep a capped fast-mode score, which never reaches the 0.5 threshold.
- **Check of the shortlist.** On the 663 structures aligned exhaustively in the first atlas, the shortlist contains 1954 of 3743 pairs at TM 0.5 or more (52%) and 867 of 1163 at 0.6 or more (75%); where both exist r = 0.997.
- **Shape groups.** Average-linkage clustering on TM-score normalised by the longer chain, cut at 0.5.
- **Lineage test.** One unit is one family in one lineage. For each shape group built by three or more families: Fisher exact test of its most common lineage against all units, Benjamini-Hochberg correction.
- **Family range, composition, map.** As in the first atlas: UniProt-wide Pfam counts with a 95% threshold; centred log-ratio composition distance within helix and sheet class; island layout (group-level t-SNE, trustworthiness 0.85). Family ranges were looked up only for families in the broad sample.

## Results

### Are some folds specific to one lineage?

Clustering gives 1,393 shape groups, 602 of them single proteins. 77 groups are built by three or more families. 4 of these are enriched in one lineage at q < 0.05, and 7 contain families from one lineage only, or from animals only.

Groups enriched in one lineage (q < 0.05):

| proteins | families | top_lineage | units_in_top | units | mix | example | p | q |
|---|---|---|---|---|---|---|---|---|
| 10 | 8 | Bacteria | 8 | 8 | 8 Bacteria | HTH-type transcriptional regulator EthR | 1.3e-06 | 0.0001 |
| 42 | 6 | Bacteria | 6 | 6 | 6 Bacteria | Chaperone protein AfaB | 4e-05 | 0.0015 |
| 33 | 12 | Archaea | 8 | 16 | 8 Archaea, 6 Bacteria, 1 Plants, 1 Vertebrates | Glycerol uptake operon antiterminator regulatory protein | 0.00025 | 0.0064 |
| 51 | 10 | Other animals | 6 | 12 | 6 Other animals, 2 Insects, 2 Vertebrates, 1 Fungi, 1 Plants | RYamide receptor | 0.0013 | 0.026 |

Groups whose families all come from one lineage, or all from animals (largest first):

| proteins | families | mix | example |
|---|---|---|---|
| 10 | 8 | 8 Bacteria | HTH-type transcriptional regulator EthR |
| 42 | 6 | 6 Bacteria | Chaperone protein AfaB |
| 12 | 6 | 4 Insects, 2 Other animals, 1 Vertebrates | Bursicon |
| 3 | 3 | 3 Fungi | Probable oxidoreductase patJ |
| 30 | 3 | 3 Bacteria | Sensor protein kinase GraS |
| 6 | 3 | 3 Bacteria | Transcriptional regulator HilD |
| 11 | 3 | 3 Other animals, 2 Vertebrates, 1 Insects | Myosin regulatory light chain 2, smooth muscle major isoform |

| lineage | proteins | families | look-alike in another lineage (TM>=0.5) | family confined to own lineage | confined and no look-alike elsewhere |
|---|---|---|---|---|---|
| Bacteria | 1557 | 379 | 72% | 171 | 85 |
| Archaea | 801 | 251 | 82% | 26 | 14 |
| Plants | 848 | 254 | 81% | 38 | 17 |
| Fungi | 1021 | 338 | 77% | 34 | 25 |
| Insects | 775 | 261 | 74% | 162 | 101 |
| Vertebrates | 949 | 316 | 72% | 168 | 105 |
| Other animals | 599 | 243 | 80% | 68 | 47 |

The 25 confined-family proteins with the weakest match in other lineages:

| lineage | protein | organism | best_TM_elsewhere | family |
|---|---|---|---|---|
| Vertebrates | Vascular endothelial growth factor D | Homo sapiens | 0.21 | PF00341: 99.7% of 11,182 UniProt sequences are from animals. |
| Insects | Early boundary activity protein 2 | Drosophila melanogaster | 0.26 | PF10523: 99.7% of 10,334 UniProt sequences are from animals. |
| Fungi | Mitochondrial distribution and morphology protein 12 | Cryptococcus deneoformans | 0.26 | PF26544: 99.3% of 1,502 UniProt sequences are from fungi. |
| Bacteria | Functional amyloid subunit FapC | Pseudomonas aeruginosa | 0.26 | PF27129: 100.0% of 1,314 UniProt sequences are from bacteria. |
| Vertebrates | P2X purinoceptor 4a | Danio rerio | 0.26 | PF00864: 97.3% of 8,296 UniProt sequences are from animals. |
| Vertebrates | Leukocyte cell-derived chemotaxin 1 | Bos taurus | 0.27 | PF04089: 100.0% of 8,372 UniProt sequences are from animals. |
| Vertebrates | Limbic system-associated membrane protein | Homo sapiens | 0.27 | PF07679: 99.7% of 242,615 UniProt sequences are from animals. |
| Vertebrates | Inhibin alpha chain | Bos taurus | 0.28 | PF00019: 100.0% of 35,191 UniProt sequences are from animals. |
| Vertebrates | Protein DVR-1 | Danio rerio | 0.28 | PF00019: 100.0% of 35,191 UniProt sequences are from animals. |
| Insects | Troponin T, skeletal muscle | Drosophila melanogaster | 0.28 | PF00992: 99.9% of 14,497 UniProt sequences are from animals. |
| Vertebrates | Neuronal growth regulator 1 | Gallus gallus | 0.28 | PF07679: 99.7% of 242,615 UniProt sequences are from animals. |
| Bacteria | Flagellar P-ring protein | Caulobacter vibrioides | 0.28 | PF02119: 99.7% of 7,551 UniProt sequences are from bacteria. |
| Vertebrates | SH3 and cysteine-rich domain-containing protein 3 | Xenopus tropicalis | 0.28 | PF16664: 100.0% of 2,421 UniProt sequences are from vertebrates. |
| Bacteria | Outer membrane porin F | Pseudomonas aeruginosa | 0.28 | PF00691: 99.8% of 92,045 UniProt sequences are from bacteria. |
| Insects | Protein trunk | Drosophila melanogaster | 0.28 | PF05806: 100.0% of 1,990 UniProt sequences are from animals. |
| Insects | Lachesin | Drosophila melanogaster | 0.29 | PF07679: 99.7% of 242,615 UniProt sequences are from animals. |
| Bacteria | Flagellar motor switch protein FliM | Caulobacter vibrioides | 0.29 | PF02154: 99.9% of 8,046 UniProt sequences are from bacteria. |
| Other animals | Protein dbl-1 | Caenorhabditis elegans | 0.29 | PF00019: 100.0% of 35,191 UniProt sequences are from animals. |
| Vertebrates | Pulmonary surfactant-associated protein A | Rattus norvegicus | 0.29 | PF00059: 98.4% of 111,294 UniProt sequences are from animals. |
| Vertebrates | SH3 and cysteine-rich domain-containing protein 3 | Danio rerio | 0.29 | PF16664: 100.0% of 2,421 UniProt sequences are from vertebrates. |
| Bacteria | Flagellar P-ring protein | Helicobacter pylori | 0.29 | PF02119: 99.7% of 7,551 UniProt sequences are from bacteria. |
| Vertebrates | CXADR-like membrane protein | Xenopus tropicalis | 0.29 | PF13927: 99.5% of 217,418 UniProt sequences are from animals. |
| Vertebrates | Growth/differentiation factor 8 | Danio rerio | 0.29 | PF00019: 100.0% of 35,191 UniProt sequences are from animals. |
| Insects | Protein Wnt-1 | Bombyx mori | 0.29 | PF00110: 100.0% of 27,643 UniProt sequences are from animals. |
| Vertebrates | P2X purinoceptor 4 | Bos taurus | 0.29 | PF00864: 97.3% of 8,296 UniProt sequences are from animals. |

### Do the densely sampled folds form single islands?

| fold | proteins | shape_groups | largest_group_share | largest_group_size_in_atlas | lineages |
|---|---|---|---|---|---|
| WD40 propeller | 95 | 1 | 1.0 | 116 | 16 Bacteria, 16 Plants, 16 Fungi, 16 Insects, 15 Vertebrates, 15 Other animals, 1 Archaea |
| Mog1p/PsbP-like? | 95 | 1 | 1.0 | 97 | 76 Bacteria, 7 Vertebrates, 5 Plants, 3 Archaea, 2 Fungi, 1 Insects, 1 Other animals |
| PLP-dependent transferase | 95 | 2 | 0.99 | 104 | 31 Bacteria, 31 Archaea, 15 Fungi, 8 Vertebrates, 5 Insects, 3 Plants, 2 Other animals |
| MFS transporter | 95 | 4 | 0.97 | 92 | 78 Bacteria, 11 Fungi, 4 Archaea, 1 Plants, 1 Vertebrates |
| Trypsin-like protease | 95 | 4 | 0.97 | 98 | 27 Insects, 26 Bacteria, 21 Other animals, 17 Vertebrates, 2 Plants, 2 Fungi |
| ACP-like | 95 | 3 | 0.92 | 87 | 68 Bacteria, 16 Plants, 6 Vertebrates, 4 Fungi, 1 Insects |
| Acid protease | 95 | 6 | 0.89 | 88 | 44 Fungi, 42 Vertebrates, 3 Other animals, 2 Bacteria, 2 Insects, 1 Archaea, 1 Plants |
| Cytochrome c | 95 | 8 | 0.78 | 80 | 19 Bacteria, 19 Plants, 19 Fungi, 18 Vertebrates, 10 Insects, 10 Other animals |
| Protein kinase (C-lobe) | 95 | 3 | 0.69 | 82 | 20 Bacteria, 18 Plants, 16 Fungi, 15 Vertebrates, 12 Other animals, 9 Archaea, 5 Insects |
| Globin | 95 | 7 | 0.68 | 71 | 22 Bacteria, 22 Plants, 22 Vertebrates, 19 Other animals, 6 Insects, 3 Fungi, 1 Archaea |
| Ferredoxin-like | 95 | 8 | 0.66 | 63 | 57 Bacteria, 36 Archaea, 2 Plants |
| GNAT acetyltransferase | 95 | 14 | 0.62 | 68 | 22 Fungi, 22 Bacteria, 21 Vertebrates, 10 Archaea, 9 Other animals, 8 Plants, 3 Insects |
| Nudix hydrolase | 95 | 8 | 0.61 | 59 | 34 Bacteria, 31 Vertebrates, 11 Fungi, 10 Plants, 5 Archaea, 3 Other animals, 1 Insects |
| C-type lectin | 35 | 11 | 0.6 | 21 | 13 Insects, 11 Vertebrates, 11 Other animals |
| Rossmann NAD(P)-binding | 95 | 14 | 0.56 | 72 | 14 Bacteria, 14 Archaea, 14 Plants, 14 Fungi, 14 Insects, 14 Other animals, 11 Vertebrates |
| Ubiquitin-like | 95 | 15 | 0.54 | 55 | 42 Fungi, 15 Insects, 11 Vertebrates, 10 Plants, 9 Other animals, 8 Bacteria |
| Immunoglobulin-like | 79 | 19 | 0.53 | 42 | 50 Bacteria, 13 Other animals, 4 Insects, 4 Plants, 4 Fungi, 3 Archaea, 1 Vertebrates |
| Thioredoxin-like | 95 | 12 | 0.51 | 55 | 15 Bacteria, 15 Plants, 14 Insects, 14 Other animals, 13 Fungi, 12 Vertebrates, 12 Archaea |
| Rhodopsin-like 7TM | 85 | 3 | 0.51 | 60 | 30 Archaea, 23 Insects, 15 Other animals, 9 Fungi, 4 Bacteria, 3 Vertebrates, 1 Plants |
| Beta-grasp (ferredoxin-like 2Fe-2S) | 95 | 7 | 0.48 | 54 | 16 Bacteria, 16 Plants, 16 Fungi, 15 Insects, 15 Vertebrates, 11 Archaea, 6 Other animals |
| RNA recognition motif | 95 | 34 | 0.46 | 47 | 20 Bacteria, 20 Archaea, 15 Plants, 15 Insects, 13 Fungi, 9 Other animals, 3 Vertebrates |
| Periplasmic binding protein II | 95 | 10 | 0.45 | 43 | 30 Bacteria, 30 Archaea, 23 Fungi, 6 Plants, 6 Vertebrates |
| HUP nucleotide-binding | 95 | 12 | 0.41 | 43 | 17 Bacteria, 16 Archaea, 16 Fungi, 15 Insects, 13 Plants, 13 Vertebrates, 5 Other animals |
| Lysozyme-like | 95 | 10 | 0.39 | 40 | 23 Plants, 23 Vertebrates, 22 Bacteria, 14 Insects, 11 Other animals, 1 Archaea, 1 Fungi |
| Alpha/beta hydrolase | 95 | 10 | 0.39 | 43 | 17 Bacteria, 17 Plants, 17 Fungi, 16 Insects, 16 Vertebrates, 7 Archaea, 5 Other animals |
| EF-hand | 95 | 21 | 0.36 | 40 | 20 Fungi, 19 Plants, 17 Bacteria, 17 Other animals, 11 Vertebrates, 11 Insects |
| Cystine knot | 34 | 13 | 0.35 | 12 | 12 Vertebrates, 11 Insects, 11 Other animals |
| Armadillo-like | 95 | 11 | 0.34 | 32 | 27 Fungi, 27 Vertebrates, 26 Bacteria, 7 Plants, 5 Insects, 3 Other animals |
| OB fold | 95 | 23 | 0.34 | 39 | 16 Bacteria, 15 Fungi, 15 Archaea, 14 Plants, 13 Vertebrates, 12 Insects, 10 Other animals |
| Leucine-rich repeat | 62 | 14 | 0.34 | 21 | 17 Plants, 17 Fungi, 14 Vertebrates, 7 Other animals, 4 Insects, 3 Bacteria |
| C2H2 zinc finger | 42 | 15 | 0.33 | 15 | 18 Insects, 14 Fungi, 4 Other animals, 4 Bacteria, 2 Vertebrates |
| SAM methyltransferase | 95 | 19 | 0.33 | 39 | 15 Bacteria, 14 Plants, 14 Fungi, 14 Insects, 13 Other animals, 13 Archaea, 12 Vertebrates |
| Histidine kinase-like ATPase | 95 | 14 | 0.32 | 30 | 91 Bacteria, 1 Plants, 1 Fungi, 1 Other animals, 1 Vertebrates |
| TPR-like | 95 | 17 | 0.32 | 33 | 22 Bacteria, 21 Vertebrates, 20 Plants, 19 Fungi, 5 Other animals, 4 Archaea, 4 Insects |
| PDZ | 58 | 19 | 0.31 | 18 | 36 Bacteria, 15 Vertebrates, 3 Fungi, 2 Other animals, 1 Archaea, 1 Insects |
| Coiled coil / leucine zipper | 89 | 57 | 0.29 | 26 | 28 Bacteria, 23 Other animals, 16 Fungi, 11 Insects, 5 Plants, 3 Archaea, 3 Vertebrates |
| P-loop NTPase | 95 | 19 | 0.29 | 55 | 16 Bacteria, 16 Archaea, 16 Fungi, 16 Insects, 16 Other animals, 12 Plants, 3 Vertebrates |
| Jelly roll | 95 | 13 | 0.26 | 34 | 16 Bacteria, 16 Plants, 16 Fungi, 15 Archaea, 14 Vertebrates, 13 Other animals, 5 Insects |
| CheY-like receiver | 95 | 9 | 0.25 | 32 | 27 Bacteria, 25 Archaea, 16 Fungi, 15 Vertebrates, 8 Plants, 2 Insects, 2 Other animals |
| TIM barrel (glycosidases) | 95 | 8 | 0.23 | 23 | 24 Bacteria, 24 Fungi, 22 Plants, 20 Vertebrates, 5 Other animals |
| TIM barrel (aldolase class I) | 95 | 16 | 0.17 | 23 | 14 Bacteria, 14 Archaea, 14 Plants, 14 Fungi, 13 Insects, 13 Vertebrates, 13 Other animals |
| Homeodomain-like | 62 | 33 | 0.15 | 10 | 38 Bacteria, 14 Fungi, 7 Archaea, 2 Insects, 1 Plants |
| SH3 | 83 | 22 | 0.14 | 12 | 38 Bacteria, 27 Vertebrates, 7 Insects, 7 Fungi, 2 Other animals, 2 Plants |
| Winged helix | 83 | 34 | 0.14 | 12 | 18 Bacteria, 18 Archaea, 13 Plants, 13 Fungi, 10 Insects, 9 Other animals, 2 Vertebrates |

### Composition outliers

80 of 6,550 sampled proteins score 3 or more.

| lineage | protein | organism | score | note |
|---|---|---|---|---|
| Vertebrates | Platelet glycoprotein Ib beta chain | Homo sapiens | 5.9 | Unusual for a helix and sheet protein (score 5.9): rich in Cys, Leu, Pro; poor in Lys, Ile, Phe. |
| Fungi | Large ribosomal subunit protein eL37B | Saccharomyces cerevisiae | 5.09 | Unusual for a helix and sheet protein (score 5.1): rich in Cys, His, Arg; poor in Glu, Ile, Asp. |
| Fungi | Large ribosomal subunit protein eL37 | Candida albicans | 4.76 | Unusual for a helix and sheet protein (score 4.8): rich in Cys, His, Arg; poor in Glu, Ile, Asp. |
| Plants | Bowman-Birk type proteinase inhibitor D-II | Glycine max | 4.53 | Unusual for a mostly sheet protein (score 4.5): rich in Cys, Met, Ser; poor in Val, Ala, Gly. |
| Fungi | Polyhydroxybutyrate depolymerase | Talaromyces funiculosus | 4.39 | Unusual for a helix and sheet protein (score 4.4): rich in Trp, Asn; poor in Glu, Arg. |
| Fungi | Penicillopepsin-1 | Penicillium janthinellum | 4.28 | Unusual for a mostly sheet protein (score 4.3): rich in Gln, Ser; poor in Arg, Met, Glu. |
| Insects | NADH-ubiquinone oxidoreductase chain 2 | Aedes aegypti | 4.09 | Unusual for a mostly helix protein (score 4.1): rich in Met, Asn, Trp; poor in Asp, Arg, Val. |
| Bacteria | DNA-binding protein HupB | Mycobacterium tuberculosis | 4.01 | Unusual for a helix and sheet protein (score 4.0): rich in Ala, Lys, Thr; poor in Tyr, Cys, Trp. |
| Bacteria | Diadenosine hexaphosphate hydrolase | Thermus thermophilus | 3.97 | Unusual for a mostly sheet protein (score 4.0): rich in Trp, Glu, Arg; poor in Ile, Gln, Cys. |
| Archaea | tRNA | Haloferax volcanii | 3.95 | Unusual for a helix and sheet protein (score 4.0): rich in Asp; poor in Lys, Ile, Gln. |
| Archaea | 2-phospho-L-lactate guanylyltransferase | Halobacterium salinarum | 3.84 | Unusual for a helix and sheet protein (score 3.8): rich in Ala, Val, Asp; poor in Gln, Lys, Cys. |
| Bacteria | RNA/DNA methyltransferase Rv2966c | Mycobacterium tuberculosis | 3.82 | Unusual for a helix and sheet protein (score 3.8): rich in Trp, Arg, Ala; poor in Lys, His. |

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
