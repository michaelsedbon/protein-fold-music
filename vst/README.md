# Protein Fold Music — plugin

A VST3 and Audio Unit version of the web app, for use inside Ableton Live or any
other DAW. It is a separate project: nothing here changes the web app.

Load it on an instrument track and press play in your host. It follows the
host's transport and tempo, so there is no MIDI cable, no IAC bus and no virtual
audio device to set up.

## What it does

- 61 AlphaFold models are built into the plugin.
- Each residue is a note, residues that touch in the fold sound together as a
  chord, and the secondary structure sets the rhythm — the same mapping the web
  app uses, including the same random seed, so a protein sounds the same in both.
- It plays through its own synth, and sends the same notes out as MIDI (melody
  on channel 1, chords 2, bass 3, drums 10) so you can drive your own instruments.
- Every control is a host parameter, so it saves with your set and can be
  automated or mapped to a controller.

## Building it yourself

Needs CMake and a C++17 compiler. JUCE is downloaded automatically.

    cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release

The results land in `build/ProteinFoldMusic_artefacts/Release/`.

GitHub Actions builds a macOS universal binary on every push to this folder;
download it from the run's artifacts.

## Regenerating the protein data

`Resources/proteins.bin` is packed from the web app's `structures.json`:

    python3 tools/make_data.py

## Not done yet

- The web app's effects panel, presets and routing: the plugin has one fixed
  delay and reverb.
- The atlas, family trees and the Evolve tab: those stay in the web app.
- The plugin is unsigned, so macOS asks before loading it the first time.
