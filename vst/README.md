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

## Building it on your Mac

Needs Apple's command line tools (`xcode-select --install`) and CMake
(`brew install cmake`). JUCE is downloaded automatically.

    cd vst
    ./build.sh

That builds it and copies the VST3 and the Audio Unit into your plugin folders.
Restart Live, rescan plugins, and it appears as *Protein Fold Music*.

A plugin you build yourself is not quarantined, so macOS asks nothing. The first
build downloads JUCE and takes a few minutes; later ones are quick.

GitHub Actions compiles the plugin on Linux on every push, as a check that the
code still builds. The macOS job there is a convenience and is often cancelled
for want of a free Apple runner, which is why the script above exists.

## Regenerating the protein data

`Resources/proteins.bin` is packed from the web app's `structures.json`:

    python3 tools/make_data.py

## Not done yet

- The web app's effects panel, presets and routing: the plugin has one fixed
  delay and reverb.
- The atlas, family trees and the Evolve tab: those stay in the web app.
- The plugin is unsigned, so macOS asks before loading it the first time.
