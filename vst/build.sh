#!/usr/bin/env bash
# Builds the plugin on your own Mac and puts it where Live will find it.
# First run downloads JUCE (about 100 MB) and takes a few minutes; later runs are quick.
set -euo pipefail
cd "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if ! command -v cmake >/dev/null 2>&1; then
  echo "CMake is missing. Install it with:  brew install cmake"
  echo "(no Homebrew? get CMake from https://cmake.org/download and tick 'add to PATH')"
  exit 1
fi
if ! xcode-select -p >/dev/null 2>&1; then
  echo "Apple's command line tools are missing. Install them with:  xcode-select --install"
  exit 1
fi

jobs="$(sysctl -n hw.ncpu 2>/dev/null || echo 4)"
echo "Configuring…"
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release "$@"
echo "Building with $jobs cores…"
cmake --build build --config Release -j "$jobs"

rel="build/ProteinFoldMusic_artefacts/Release"
[ -d "$rel" ] || rel="build/ProteinFoldMusic_artefacts"

vst3dir="$HOME/Library/Audio/Plug-Ins/VST3"
audir="$HOME/Library/Audio/Plug-Ins/Components"
mkdir -p "$vst3dir" "$audir"

installed=0
if compgen -G "$rel/VST3/*.vst3" >/dev/null; then
  rm -rf "$vst3dir/Protein Fold Music.vst3"
  cp -R "$rel"/VST3/*.vst3 "$vst3dir/"
  echo "VST3 installed in $vst3dir"
  installed=1
fi
if compgen -G "$rel/AU/*.component" >/dev/null; then
  rm -rf "$audir/Protein Fold Music.component"
  cp -R "$rel"/AU/*.component "$audir/"
  echo "Audio Unit installed in $audir"
  installed=1
fi
if compgen -G "$rel/Standalone/*.app" >/dev/null; then
  echo "Standalone app: $rel/Standalone"
fi

if [ "$installed" = "1" ]; then
  echo
  echo "Done. Restart Ableton Live, rescan plugins in Settings > Plug-Ins,"
  echo "then drop 'Protein Fold Music' on a MIDI track and press play."
else
  echo "The build finished but no plugin was found under $rel — tell Claude what this printed."
  exit 1
fi
