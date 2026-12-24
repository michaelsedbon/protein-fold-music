# Protein fold music

Turn AlphaFold protein structures into music. Each residue is a note; residues
that touch in the folded structure sound together as chords, so the fold shapes
the harmony. A 3D model, a piano roll and a contact map light up together as it
plays.

It is one static page (`index.html`) plus one data file (`structures.json`).
There is no build step and no server code.

## Run it

Open `index.html` in Chrome, Edge or Firefox. Double-clicking the file works.
Nothing is installed, no account is needed, and it runs offline: every file it
uses is in this folder.

You can also serve the folder (`python3 -m http.server 8000`) or enable GitHub
Pages for this repository (Settings → Pages → deploy from the main branch, root
folder) and open the Pages URL.

## What it does

- **Pitch.** The 20 amino acids are sorted by a property (hydrophobicity, size,
  abundance or alphabetical) and laid on 20 consecutive steps of a scale
  (12 scales, any root).
- **Chords from contacts.** For each residue, the nearest residues within the
  contact distance (Cβ–Cβ, default 8 Å) that are far apart along the chain play
  their notes underneath.
- **Rhythm and bass.** Helix residues are half beats, strand residues full
  beats, loops three quarters. **Note value** scales all of that against the
  beat — quarter, eighth, sixteenth, triplets — so the same protein can run at
  a walk or a sprint and stay in time with Ableton. Each helix holds the root in the bass, each
  strand the fifth. Helix and strand are estimated from Cα geometry.
- **Disorder.** Where AlphaFold's confidence (pLDDT) is under 70, timing
  loosens, pitch drifts and reverb increases.
- **Moving through the fold.** Sweep a cutting plane across the 3D view to play
  residues in spatial order, click a residue to jump there, or loop a segment.
- **Family trees.** For 16 well-known families and the largest families in the
  atlas: a phylogeny (MAFFT, IQ-TREE) with maximum-likelihood ancestral
  sequences at every branching point. Tips and ancestors are both playable; an
  ancestor borrows the shape of its closest living relative. With a loop set,
  the same alignment columns keep playing as you move through the tree.
- **Explainers.** A "?" beside every control says what it does.
- **Looping.** Loop the whole chain, one structural element, or any residue
  range: type the range, set start and end at the playhead, drag the loop's
  edges, step segment by segment, halve or double it. "Snap to whole bars"
  pads the loop to a whole number of 4-beat bars so it stays aligned in a DAW.
- **Fold space.** 61 hand-picked models grouped by fold class, plus Human health,
  Disordered and Seven-helix family groups, and the atlas proteins by lineage. Load any other AlphaFold `.pdb` or
  `.cif` file from the page.
- **Protein space.** A 3D map of 6,550 AlphaFold models from seven lineages: a broad sample plus 44 common folds sampled densely
  (bacteria, archaea, plants, fungi, insects, vertebrates, other animals).
  Each group of look-alike shapes is drawn as an island. Colour by lineage, by
  where the protein's family occurs across life, by shape group or by
  composition; filter to islands, lineage-confined families or composition
  outliers; click any point to load and play it. Coordinates load on demand
  from `atlas/`. Methods, results and limits are in `analysis/REPORT.md`.
- **Same fold, different sequence.** Superpose two proteins, get a TM-score and
  sequence identity, rank the whole library against one protein, and play the
  second protein as an aligned second voice.
- **Synth, effects and routing.** Each voice has its own subtractive synth
  (two oscillators, resonant filter with envelope, ADSR, presets) and a channel
  strip with level, pan, mute, solo and sends to a shared delay and reverb.
  Drive and chorus sit on the mix. Each voice can go to the synth, MIDI or both.
- **Drums from the fold.** One step per residue. Fold groove: kick on buried
  residues, snare where a helix or strand begins, clap on long-range contacts,
  hats elsewhere. Hydrophobic pulse: kick on greasy residues, snare on charged
  ones, which follows the 3.6-residue period of helices and the 2-residue
  period of strands.
- **MIDI.** Web MIDI output on channels 1 to 4 (melody, chords, bass, second
  protein) and channel 10 for drums (General MIDI notes 36, 38, 39, 42, 46),
  with optional MIDI clock, start and stop so a DAW follows the tempo
  and transport. Use a virtual or network MIDI port (IAC or Network Session on
  macOS, loopMIDI or rtpMIDI on Windows).

## Use it with Ableton Live

Live leads and the app follows. One MIDI cable does both directions: Live's
clock comes in, the app's notes go back out.

1. Turn on the IAC Driver once (Audio MIDI Setup → Window → Show MIDI Studio →
   double-click IAC Driver → tick "Device is online"). One bus is enough.
2. In Live, Settings → Link, Tempo & MIDI → MIDI Ports: **Sync** on for
   *Output: IAC Driver (Bus 1)*, **Track** on for *Input: IAC Driver (Bus 1)*.
3. In the app, press **Ableton mode** once. It finds the port, follows Live's
   play, stop, tempo and position, and remembers the port for next time.
4. Add MIDI tracks in Live with that port as input: channel 1 melody,
   2 chords, 3 bass, 4 second protein, 10 drums.

**App sound** next to it silences the app's own synth while the MIDI keeps
flowing, so Live's instruments are the only sound.

These controls appear only when the page is opened directly in Chrome or Edge,
which are the browsers that grant Web MIDI.

Several of these apps can share one Live set, each on its own MIDI channels:
**[SEVERAL_APPS.md](SEVERAL_APPS.md)**.

**[SETUP.md](SETUP.md) has the whole thing step by step**, including getting the
app's own synth into Live as audio and what to do when it goes wrong.
`tools/mac-setup.sh` does the Mac side for you.

## Files

| Path | What it is |
|---|---|
| `index.html` | The whole app: markup, styles and script |
| `structures.json` | Cα/Cβ coordinates, sequence and pLDDT for the bundled models |
| `structures.js` | The same data as a script, so the page also loads from disk |
| `vendor/` | three.js and its orbit controls, for the 3D view |
| `atlas.js` | Atlas annotations: map positions, family ranges, neighbours, tree index |
| `atlas/` | Atlas coordinates, one file per lineage, loaded on demand |
| `families/` | One file per family tree: members, ancestors, alignment columns |
| `analysis/` | Report and tables behind the atlas |
| `tools/build_structures.py` | Rebuilds `structures.json` from AlphaFold DB |

three.js r128 (MIT licence, see `vendor/THREE-LICENSE`) is bundled in `vendor/`.

## Limits

- Secondary structure is a geometric estimate, not DSSP.
- TM-scores come from a compact TM-align style method written for the page.
  On eight test pairs they were within about 0.02 of the reference TM-align
  program, with one pair 0.09 low. Very short proteins score misleadingly high.
- AlphaFold's coordinates for disordered regions are not a real conformation.
- Pitch drift in disordered regions is not sent over MIDI.
- The MIDI file export button only works inside Claude; elsewhere use the live
  MIDI output and record in your DAW.

## Data and credits

Structures come from the [AlphaFold Protein Structure Database](https://alphafold.ebi.ac.uk/)
(EMBL-EBI and Google DeepMind), licensed CC BY 4.0. Cite Jumper et al., *Nature*
2021 and Varadi et al., *Nucleic Acids Research* 2024 when you reuse them.

Inspired by the protein sonification work of Markus Buehler's group at MIT
([ACS Nano 2019](https://doi.org/10.1021/acsnano.9b02180)). The mapping here is
a different, simpler scheme.
