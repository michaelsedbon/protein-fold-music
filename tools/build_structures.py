#!/usr/bin/env python3
"""Rebuild structures.json from the AlphaFold Protein Structure Database.

Usage:  python3 tools/build_structures.py            (writes ./structures.json and ./structures.js)
        python3 tools/build_structures.py out.json

For every UniProt accession in `lib` this downloads the current AlphaFold model
(PDB format), keeps the C-alpha and C-beta coordinates (0.1 A integers), the
sequence and the per-residue pLDDT, and writes one JSON record per line.
Only the standard library is needed. Edit `lib` to change the bundled proteins:
(UniProt accession, display name, group, one-line note).
"""
import json, os, sys, tempfile, urllib.request

dst = sys.argv[1] if len(sys.argv) > 1 else "structures.json"
src = tempfile.mkdtemp(prefix="afdb_")
T={'ALA':'A','ARG':'R','ASN':'N','ASP':'D','CYS':'C','GLN':'Q','GLU':'E','GLY':'G','HIS':'H','ILE':'I','LEU':'L','LYS':'K','MET':'M','PHE':'F','PRO':'P','SER':'S','THR':'T','TRP':'W','TYR':'Y','VAL':'V'}
ALSO = {"P08100": ["Seven-helix family"], "P07550": ["Seven-helix family"], "P02945": ["Seven-helix family"]}

def fetch(u):
    with urllib.request.urlopen(f"https://alphafold.ebi.ac.uk/api/prediction/{u}", timeout=60) as r:
        j = json.load(r)[0]
    urllib.request.urlretrieve(j["pdbUrl"], os.path.join(src, u + ".pdb"))
    keys = ["uniprotAccession","uniprotId","uniprotDescription","organismScientificName","latestVersion"]
    json.dump({k: j.get(k) for k in keys}, open(os.path.join(src, u + ".json"), "w"))

lib = [
("P01542","Crambin","Small and toy","46 residues, two helices and a tiny sheet. The toy example."),
("P01308","Insulin (precursor)","Small and toy","Two short helical chains joined by a floppy C-peptide."),
("P00974","Trypsin inhibitor BPTI","Small and toy","Classic folding model with a disordered signal and pro region."),
("P69905","Hemoglobin α","All α","Globin fold: eight helices packed around the heme pocket."),
("P02144","Myoglobin","All α","Globin fold, the first protein structure ever solved."),
("P0DP23","Calmodulin","All α","Two EF-hand lobes joined by one long central helix."),
("P09493","Tropomyosin","All α","A single 284-residue helix. Almost no long-range contacts as a monomer."),
("P42212","Green fluorescent protein","All β","11-strand β-barrel around a central helix."),
("P02766","Transthyretin","All β","β-sandwich."),
("P61769","β2-microglobulin","All β","Immunoglobulin fold, a seven-strand β-sandwich."),
("P00441","Superoxide dismutase","All β","Greek-key β-barrel."),
("P22629","Streptavidin","All β","Eight-strand up-and-down β-barrel."),
("P02866","Concanavalin A","All β","Jelly-roll β-sandwich."),
("P00918","Carbonic anhydrase II","All β","Large twisted central β-sheet."),
("P60174","Triosephosphate isomerase","α/β","TIM barrel: eight βα units in a ring."),
("P0AE67","CheY","α/β","Flavodoxin-like fold, five βα units."),
("P01112","H-Ras","α/β","P-loop GTPase with a flexible C-terminal tail."),
("P0AA25","Thioredoxin","α/β","Thioredoxin fold."),
("P0ABQ4","Dihydrofolate reductase","α/β","Eight-strand sheet flanked by four helices."),
("P00698","Lysozyme","α+β","Helical lobe plus a small β lobe."),
("P61823","Ribonuclease A","α+β","Three helices over a V-shaped sheet."),
("P00648","Barnase","α+β","Helices at the start, sheet at the end."),
("P63165","SUMO-1","α+β","Ubiquitin-like β-grasp with a disordered N-terminal tail."),
("P0CG47","Polyubiquitin-B","α+β","Three ubiquitin copies in a row. Listen for the motif repeating."),
("P42771","p16 INK4a","Repeats","Four ankyrin repeats, helix-turn-helix stacked side by side."),
("P13489","Ribonuclease inhibitor","Repeats","15 leucine-rich repeats bent into a horseshoe."),
("P62873","G protein β1","Repeats","Seven-bladed WD40 β-propeller."),
("P02945","Bacteriorhodopsin","Membrane","Seven transmembrane helices."),
("P29972","Aquaporin-1","Membrane","Six-helix water channel with two re-entrant half helices."),
("P0A910","OmpA","Membrane","Eight-strand membrane β-barrel plus a periplasmic domain."),
("P07550","β2 adrenergic receptor","Membrane","GPCR: seven helices with long disordered loops and tail."),
("P37840","α-Synuclein","Disordered","Intrinsically disordered. AlphaFold draws helices it adopts on membranes."),
("P06454","Prothymosin α","Disordered","Fully disordered, extremely acidic."),
("Q13541","4E-BP1","Disordered","Disordered until it binds eIF4E."),
("P46527","p27 Kip1","Disordered","Disordered CDK inhibitor that folds on binding."),
("P16949","Stathmin","Disordered","Disordered alone, one long helix when bound to tubulin."),
("P04156","Prion protein","Disordered","Disordered N-terminal half, helical C-terminal domain."),
("P04637","p53","Disordered","Disordered ends around a folded DNA-binding β-sandwich."),
("P03069","GCN4","Disordered","Disordered activation domain ending in a leucine-zipper helix."),
("P68871","Hemoglobin β","Human health","Globin fold. One change, Glu to Val at position 7 of this chain, causes sickle cell disease."),
("P01116","K-Ras","Human health","P-loop GTPase. Mutations at Gly12 are among the most common drivers of cancer."),
("P99999","Cytochrome c","Human health","Small heme protein of the respiratory chain. Its release from mitochondria triggers cell death."),
("P41159","Leptin","Human health","Four-helix hormone that reports fat stores. Its absence causes severe obesity."),
("P01241","Growth hormone","Human health","Four-helix bundle hormone. Too little causes growth failure."),
("P01588","Erythropoietin","Human health","Four-helix hormone that drives red blood cell production. Used to treat anaemia."),
("P05231","Interleukin-6","Human health","Four-helix cytokine that drives inflammation. Blocked by arthritis drugs."),
("P01375","Tumor necrosis factor","Human health","β jelly-roll cytokine. Target of widely used anti-inflammatory antibodies."),
("Q15116","PD-1","Human health","Immunoglobulin-fold receptor that restrains T cells. Blocking it is a major cancer immunotherapy."),
("P08100","Rhodopsin","Human health","Light sensor of rod cells, a seven-helix receptor. Mutations cause retinitis pigmentosa."),
("P02649","Apolipoprotein E","Human health","Helical lipid carrier. The E4 variant is the strongest common genetic risk factor for Alzheimer's disease."),
("P01275","Proglucagon","Human health","Mostly disordered precursor. It is cut into glucagon and GLP-1, the hormone that diabetes and obesity drugs imitate."),
("P10997","Amylin precursor","Human health","The mature peptide forms amyloid in the pancreas in type 2 diabetes."),
("P04000","Red cone opsin","Seven-helix family","Colour vision. A close relative of rhodopsin; changes here cause red-green colour blindness."),
("P03999","Blue cone opsin","Seven-helix family","Colour vision in short-wavelength cones."),
("Q9UHM6","Melanopsin","Seven-helix family","Light sensor in the retina that sets the body clock. Long disordered tail."),
("Q9H255","Olfactory receptor 51E2","Seven-helix family","A smell receptor, from the largest receptor family in the genome."),
("P51681","CCR5","Seven-helix family","Chemokine receptor that HIV uses to enter cells."),
("P35372","μ-opioid receptor","Seven-helix family","The receptor for morphine and the body's own endorphins."),
("P43220","GLP-1 receptor","Seven-helix family","A different receptor class with a large outer domain. It binds GLP-1, which is cut from proglucagon."),
("P42196","Sensory rhodopsin II","Seven-helix family","Microbial light sensor. Seven helices and retinal like animal rhodopsin, with no detectable sequence similarity."),
("Q8RUT8","Channelrhodopsin-2","Seven-helix family","Light-gated ion channel from green algae, the main tool of optogenetics. Long disordered tail."),
]
for u, *_ in lib:
    print('fetching', u); fetch(u)

with open(dst,"w") as f:
    f.write("[\n")
    for k,(u,name,cls,note) in enumerate(lib):
        meta=json.load(open(os.path.join(src,u+".json")))
        seq=[];ca=[];cb=[];pl=[];cur=None;rec={}
        def flush():
            if rec.get('CA'):
                seq.append(rec['aa']);ca.extend(rec['CA']);cb.extend(rec.get('CB',rec['CA']));pl.append(rec['b'])
        for line in open(os.path.join(src,u+".pdb")):
            if line.startswith("ATOM"):
                an=line[12:16].strip();rn=line[17:20];num=line[22:27]
                if num!=cur:
                    flush();rec={'aa':T.get(rn,'X')};cur=num
                if an in('CA','CB'):
                    rec[an]=[round(float(line[30:38])*10),round(float(line[38:46])*10),round(float(line[46:54])*10)]
                    if an=='CA':rec['b']=round(float(line[60:66]))
        flush()
        d=dict(id=u,name=name,cls=cls,note=note,org=meta["organismScientificName"].split(" (")[0],entry=meta["uniprotId"],ver=meta["latestVersion"],seq="".join(seq),plddt=pl,ca=ca,cb=cb)
        if u in ALSO: d["also"]=ALSO[u]
        assert len(seq)*3==len(ca)==len(cb), u
        f.write(json.dumps(d,separators=(",",":"),ensure_ascii=False)+(",\n" if k<len(lib)-1 else "\n"))
        print(u,len(seq),sum(pl)/len(pl))
    f.write("]\n")

# Same data as a script, so index.html also works when opened straight from disk.
js = os.path.splitext(dst)[0] + ".js"
with open(dst) as f, open(js, "w") as g:
    g.write("// Generated by tools/build_structures.py. Same data as structures.json, loadable from a file:// page.\nwindow.STRUCTURES=" + f.read().strip() + ";\n")
