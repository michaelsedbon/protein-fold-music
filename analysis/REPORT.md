# Protein shape atlas across seven lineages

## What was done

- **Sample.** 602 reviewed UniProt proteins, 80 to 400 residues, 86 from each of seven lineages (bacteria, archaea, plants, fungi, insects, vertebrates, other animals), drawn from 48 species, at most one per Pfam family within a lineage. Only confident AlphaFold models were kept (mean pLDDT 70 or more, at most 25% of residues under 50).
- **Shape comparison.** All 663 structures (the sample plus the app's 61 hand-picked proteins) were aligned against each other with Foldseek 11 in TM-align mode: 439,569 comparisons.
- **Check.** Against the reference TM-align program on 15,470 values, Pearson r = 0.970 and the mean absolute difference is 0.020. Of 194 values at 0.5 or more in the reference, Foldseek also gives 0.5 or more for 186.
- **Shape groups.** Average-linkage clustering on TM-score normalised by the longer chain, cut at 0.5.
- **Family range.** For each of 619 Pfam families, all UniProtKB sequences were counted by lineage. A family is "confined" when 95% or more of its sequences are in one lineage.
- **Composition.** Centred log-ratio of the 20 amino-acid frequencies; distance to the centroid of the protein's helix and sheet class, as a robust z-score.
- **Map.** 3D t-SNE of 1 minus the mean TM-score; trustworthiness 0.84 at 15 neighbours.

The hand-picked proteins are placed on the map but excluded from every statistic below.

## Results

### Are some folds specific to one lineage?

Not at the level of shape groups. Clustering gives 475 groups, 377 of them single proteins. Of the 16 groups with four or more sampled members, none is significantly enriched in one lineage (Fisher exact test, Benjamini-Hochberg; smallest q = 0.067).

|   size | top_lineage   |   n_top |     p | mix                                           | example                                                  |     q |
|-------:|:--------------|--------:|------:|:----------------------------------------------|:---------------------------------------------------------|------:|
|      9 | Bacteria      |       5 | 0.004 | 5 Bacteria, 2 Archaea, 1 Fungi, 1 Vertebrates | Glycerol uptake operon antiterminator regulatory protein | 0.067 |
|      5 | Bacteria      |       3 | 0.023 | 3 Bacteria, 1 Archaea, 1 Fungi                | 3-dehydroquinate dehydratase 2                           | 0.121 |
|      5 | Archaea       |       3 | 0.023 | 3 Archaea, 1 Bacteria, 1 Insects              | Ribosomal RNA small subunit methyltransferase G          | 0.121 |
|      6 | Archaea       |       3 | 0.041 | 3 Archaea, 2 Bacteria, 1 Fungi                | Imidazole glycerol phosphate synthase subunit HisH       | 0.163 |
|      4 | Bacteria      |       2 | 0.1   | 2 Bacteria, 1 Archaea, 1 Fungi                | Glycerol-3-phosphate dehydrogenase                       | 0.2   |
|      4 | Bacteria      |       2 | 0.1   | 2 Bacteria, 2 Archaea                         | Acetylornithine aminotransferase                         | 0.2   |
|      4 | Bacteria      |       2 | 0.1   | 2 Bacteria, 1 Archaea, 1 Other animals        | 7-methyl-GTP pyrophosphatase                             | 0.2   |
|      4 | Other animals |       2 | 0.1   | 2 Other animals, 1 Fungi, 1 Vertebrates       | Calcineurin subunit B                                    | 0.2   |

The eight most lineage-skewed groups are shown; the full table is in `shape_groups_lineage_test.csv`.

The signal is at the level of single proteins. 112 of 602 sampled proteins belong to a family confined to their own lineage, and 75 of those have no structure scoring 0.5 or more in any other lineage.

| lineage       |   proteins | look-alike in another lineage (TM>=0.5)   |   family confined to own lineage |   confined and no look-alike elsewhere |
|:--------------|-----------:|:------------------------------------------|---------------------------------:|---------------------------------------:|
| Bacteria      |         86 | 59%                                       |                               25 |                                     13 |
| Archaea       |         86 | 53%                                       |                                5 |                                      4 |
| Plants        |         86 | 48%                                       |                                9 |                                      7 |
| Fungi         |         86 | 51%                                       |                               10 |                                      8 |
| Insects       |         86 | 44%                                       |                               21 |                                     13 |
| Vertebrates   |         86 | 48%                                       |                               26 |                                     19 |
| Other animals |         86 | 57%                                       |                               16 |                                     11 |

The 25 confined proteins with the weakest match elsewhere:

| lineage       | protein                                                                | organism                      |   best_TM_elsewhere | family                                                           |
|:--------------|:-----------------------------------------------------------------------|:------------------------------|--------------------:|:-----------------------------------------------------------------|
| Other animals | Fibropellin-2                                                          | Strongylocentrotus purpuratus |                0.28 | PF00008: 99.3% of 104,814 UniProt sequences are from animals.    |
| Vertebrates   | CXADR-like membrane protein                                            | Xenopus tropicalis            |                0.29 | PF13927: 99.5% of 217,418 UniProt sequences are from animals.    |
| Insects       | Protein decapentaplegic                                                | Tribolium castaneum           |                0.29 | PF00019: 100.0% of 35,191 UniProt sequences are from animals.    |
| Fungi         | Mitochondrial distribution and morphology protein 12                   | Cryptococcus deneoformans     |                0.29 | PF26544: 99.3% of 1,502 UniProt sequences are from fungi.        |
| Fungi         | AA9 family lytic polysaccharide monooxygenase C                        | Aspergillus fumigatus         |                0.3  | PF03443: 99.6% of 15,318 UniProt sequences are from fungi.       |
| Insects       | Cyclic GMP-AMP synthase-like receptor                                  | Tribolium castaneum           |                0.32 | PF03281: 100.0% of 8,054 UniProt sequences are from animals.     |
| Vertebrates   | Calponin-1                                                             | Gallus gallus                 |                0.32 | PF00402: 99.6% of 8,235 UniProt sequences are from animals.      |
| Other animals | C-type lectin domain-containing protein 38                             | Caenorhabditis elegans        |                0.33 | PF00059: 98.4% of 111,294 UniProt sequences are from animals.    |
| Vertebrates   | Ciliogenesis-associated TTC17-interacting protein                      | Danio rerio                   |                0.33 | PF21772: 99.5% of 1,090 UniProt sequences are from animals.      |
| Bacteria      | Small ribosomal subunit biogenesis GTPase RsgA                         | Synechocystis sp.             |                0.33 | PF03193: 96.0% of 20,222 UniProt sequences are from bacteria.    |
| Insects       | Serine protease grass                                                  | Drosophila melanogaster       |                0.33 | PF12032: 99.9% of 3,193 UniProt sequences are from animals.      |
| Vertebrates   | Gremlin-1                                                              | Gallus gallus                 |                0.33 | PF03045: 100.0% of 5,404 UniProt sequences are from animals.     |
| Other animals | Nuclear hormone receptor family member nhr-69                          | Caenorhabditis elegans        |                0.34 | PF00104: 100.0% of 82,785 UniProt sequences are from animals.    |
| Vertebrates   | Nanos homolog 3                                                        | Danio rerio                   |                0.34 | PF05741: 100.0% of 2,811 UniProt sequences are from animals.     |
| Fungi         | Presequence translocated-associated motor subunit pam17, mitochondrial | Neurospora crassa             |                0.34 | PF08566: 98.5% of 1,502 UniProt sequences are from fungi.        |
| Fungi         | DSC E3 ubiquitin ligase complex subunit 3                              | Saccharomyces cerevisiae      |                0.34 | PF10302: 99.2% of 1,377 UniProt sequences are from fungi.        |
| Bacteria      | Methyl-accepting chemotaxis protein McpA                               | Pseudomonas aeruginosa        |                0.34 | PF00015: 97.9% of 146,024 UniProt sequences are from bacteria.   |
| Vertebrates   | Galactose-3-O-sulfotransferase 2                                       | Mus musculus                  |                0.34 | PF06990: 97.5% of 5,904 UniProt sequences are from animals.      |
| Insects       | Odorant receptor Or2                                                   | Anopheles gambiae             |                0.35 | PF02949: 99.9% of 27,797 UniProt sequences are from insects.     |
| Other animals | Cyclic GMP-AMP synthase-like receptor                                  | Hydra vulgaris                |                0.35 | PF03281: 100.0% of 8,054 UniProt sequences are from animals.     |
| Plants        | TPD1 protein homolog 1A                                                | Oryza sativa subsp. japonica  |                0.35 | PF24068: 100.0% of 3,637 UniProt sequences are from plants.      |
| Insects       | Arginine kinase                                                        | Apis mellifera                |                0.36 | PF02807: 95.4% of 7,743 UniProt sequences are from animals.      |
| Fungi         | Hypoxia responsive morphology factor A                                 | Aspergillus fumigatus         |                0.36 | PF28647: 100.0% of 103 UniProt sequences are from fungi.         |
| Vertebrates   | F-box only protein 32                                                  | Mus musculus                  |                0.36 | PF27582: 100.0% of 2,097 UniProt sequences are from vertebrates. |
| Bacteria      | D-alanyl-D-alanine carboxypeptidase DacB2                              | Mycobacterium tuberculosis    |                0.36 | PF00768: 99.2% of 32,099 UniProt sequences are from bacteria.    |

These are candidates, not proof. Each lineage is represented by 86 proteins, so "no look-alike elsewhere" means none among about 500 proteins from other lineages. Well-known animal domains such as EGF-like, immunoglobulin-like and C-type lectin appear in this list for that reason.

### Composition outliers

8 of 602 sampled proteins score 3 or more.

| lineage       | protein                                      | organism                   |   score | note                                                                                             |
|:--------------|:---------------------------------------------|:---------------------------|--------:|:-------------------------------------------------------------------------------------------------|
| Plants        | Bowman-Birk type proteinase inhibitor D-II   | Glycine max                |    4.02 | Unusual for a mostly sheet protein (score 4.0): rich in Cys, Ser, Asp; poor in Val, Ala, Gly.    |
| Insects       | NADH-ubiquinone oxidoreductase chain 2       | Aedes aegypti              |    3.89 | Unusual for a mostly helix protein (score 3.9): rich in Met, Asn, Trp; poor in Asp, Arg, Val.    |
| Bacteria      | Flagellin FljO                               | Caulobacter vibrioides     |    3.73 | Unusual for a mostly helix protein (score 3.7): rich in Thr, Ala, Ser; poor in Pro, Tyr, Cys.    |
| Archaea       | Lycopene beta-cyclase                        | Halobacterium salinarum    |    3.69 | Unusual for a mostly helix protein (score 3.7): rich in Trp, Ala; poor in Lys, His, Asn.         |
| Insects       | NADH-ubiquinone oxidoreductase chain 4L      | Aedes aegypti              |    3.44 | Unusual for a mostly helix protein (score 3.4): rich in Met, Cys, Phe; poor in Ala, Pro, Lys.    |
| Other animals | Large ribosomal subunit protein eL37         | Schistosoma mansoni        |    3.31 | Unusual for a helix and sheet protein (score 3.3): rich in Cys, Arg, His; poor in Asp, Glu, Ile. |
| Vertebrates   | Tropomyosin alpha-1 chain                    | Gallus gallus              |    3.12 | Unusual for a mostly helix protein (score 3.1): rich in Glu, Lys, Asp; poor in Pro, Phe, Trp.    |
| Insects       | Cytochrome c oxidase subunit 3               | Aedes aegypti              |    3.02 | Unusual for a mostly helix protein (score 3.0): rich in Trp, His, Phe; poor in Lys, Arg.         |
| Bacteria      | Pyridoxal 5'-phosphate synthase subunit PdxT | Mycobacterium tuberculosis |    2.85 | Typical for a helix and sheet protein (score 2.9).                                               |
| Other animals | Tropomyosin-1                                | Schistosoma mansoni        |    2.85 | Typical for a mostly helix protein (score 2.9).                                                  |

Three of the top eight are mitochondrially encoded insect proteins, whose genomes are AT-rich and use a different genetic code.

By lineage, archaeal proteins in this sample carry more glutamate (+2.1 percentage points over the sample mean) and isoleucine (+1.9), and bacterial proteins more alanine (+2.5). This follows the species chosen (several heat- or salt-loving archaea, GC-rich bacteria) as much as the lineages.

## Limits

- The confidence filter removed 26 to 34 of 135 candidates in each eukaryote group but 0 to 3 in bacteria and archaea, so disordered and recently evolved eukaryote proteins are under-represented.
- One protein per Pfam family per lineage keeps the sample diverse but means a lineage-specific fold usually appears once, which is why group-level tests have little power.
- UniProt is dominated by bacterial sequences and unevenly sampled; small families can look confined by chance, and contamination or gene transfer can make confined families look widespread.
- Pfam families are defined by sequence, so "confined family" is a statement about detectable sequence similarity, not about shape.
- Helix and strand content come from a C-alpha geometry rule, not DSSP.
- Viruses are absent: AlphaFold DB has almost no viral proteins.

Per-protein values are in `atlas_proteins.csv` and the per-lineage summary in `lineage_summary.csv`.
