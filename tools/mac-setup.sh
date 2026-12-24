#!/bin/bash
# Protein fold music - Mac setup.
# Turns on the IAC MIDI driver, optionally installs BlackHole, and checks both.
# The two switches inside Ableton Live are left to you: Live keeps them in its
# own preferences file, and editing that behind its back can lose settings.

set -uo pipefail

CHECK_ONLY=0
WANT_AUDIO=ask
for a in "$@"; do
  case "$a" in
    --check)    CHECK_ONLY=1 ;;
    --audio)    WANT_AUDIO=yes ;;
    --no-audio) WANT_AUDIO=no ;;
    -h|--help)
      echo "usage: $(basename "$0") [--check] [--audio|--no-audio]"
      echo "  --check     report what is set up, change nothing"
      echo "  --audio     install BlackHole without asking"
      echo "  --no-audio  skip BlackHole"
      exit 0 ;;
    *) echo "unknown option: $a (try --help)"; exit 2 ;;
  esac
done

say()  { printf '\n\033[1m%s\033[0m\n' "$*"; }
ok()   { printf '  \033[32mok\033[0m    %s\n' "$*"; }
warn() { printf '  \033[33m----\033[0m  %s\n' "$*"; }
bad()  { printf '  \033[31mno\033[0m    %s\n' "$*"; }

[ "$(uname)" = "Darwin" ] || { bad "This script is for macOS."; exit 1; }

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

# ---------------------------------------------------------------- MIDI helper
# CoreMIDI will not be driven from the shell, so a small Swift program does it.
# Note: CoreMIDI calls the IAC endpoint "Bus 1"; only its parent device is
# named "IAC Driver". The display name joins the two, which is what Live and
# the browser show, so that is what we match on.
HAVE_SWIFT=0
if xcode-select -p >/dev/null 2>&1 && command -v swift >/dev/null 2>&1; then
  HAVE_SWIFT=1
  cat > "$TMP/midi.swift" <<'SWIFTEOF'
import CoreMIDI
import Foundation

var client = MIDIClientRef()
MIDIClientCreate("pfm-setup" as CFString, nil, nil, &client)

func str(_ o: MIDIObjectRef, _ prop: CFString) -> String {
  var cf: Unmanaged<CFString>?
  if MIDIObjectGetStringProperty(o, prop, &cf) == noErr, let cf = cf {
    return cf.takeRetainedValue() as String
  }
  return ""
}

// What a person sees: "IAC Driver Bus 1", not the bare endpoint name "Bus 1".
func shown(_ e: MIDIEndpointRef) -> String {
  let d = str(e, kMIDIPropertyDisplayName)
  if !d.isEmpty { return d }
  let n = str(e, kMIDIPropertyName)
  var ent = MIDIEntityRef()
  if MIDIEndpointGetEntity(e, &ent) == noErr {
    var dev = MIDIDeviceRef()
    if MIDIEntityGetDevice(ent, &dev) == noErr {
      let dn = str(dev, kMIDIPropertyName)
      if !dn.isEmpty && dn != n { return dn + " " + n }
    }
  }
  return n
}

let mode = CommandLine.arguments.count > 1 ? CommandLine.arguments[1] : "list"
switch mode {
case "enable":
  var touched = false
  for i in 0..<MIDIGetNumberOfDevices() {
    let dev = MIDIGetDevice(i)
    if str(dev, kMIDIPropertyName).lowercased().contains("iac") {
      touched = true
      let st = MIDIObjectSetIntegerProperty(dev, kMIDIPropertyOffline, 0)
      print(st == noErr ? "enabled" : "refused \(st)")
    }
  }
  if !touched { print("absent") }
default:
  for i in 0..<MIDIGetNumberOfSources()      { print("in|"  + shown(MIDIGetSource(i))) }
  for i in 0..<MIDIGetNumberOfDestinations() { print("out|" + shown(MIDIGetDestination(i))) }
}
SWIFTEOF
fi

midi() {
  [ "$HAVE_SWIFT" = 1 ] || return 1
  swift "$TMP/midi.swift" "$1" 2>/dev/null
}

iac_name() { midi list | grep -i '^in|' | grep -i iac | head -1 | cut -d'|' -f2; }
iac_live() { [ -n "$(iac_name)" ]; }

ports() {
  echo "  Every MIDI port this Mac offers right now:"
  local any=0
  while IFS='|' read -r dir nm; do
    [ -n "${nm:-}" ] || continue
    any=1
    printf '    %-4s %s\n' "$dir" "$nm"
  done < <(midi list)
  [ "$any" = 1 ] || echo "    (none)"
}

# -------------------------------------------------------------------- the MIDI
say "1. The MIDI cable (IAC Driver)"

if [ "$HAVE_SWIFT" = 0 ]; then
  warn "Xcode command line tools are missing, so I cannot read or set MIDI."
  warn "Install them with:  xcode-select --install"
  warn "Then do it by hand: Audio MIDI Setup, Window > Show MIDI Studio,"
  warn "double-click IAC Driver, tick 'Device is online'."
elif iac_live; then
  ok "IAC Driver is online: $(iac_name)"
  [ "$CHECK_ONLY" = 1 ] && ports
elif [ "$CHECK_ONLY" = 1 ]; then
  bad "No IAC input port. It is probably offline."
  ports
  warn "Run without --check to turn it on."
else
  case "$(midi enable)" in
    enabled*)
      sleep 1
      if iac_live; then ok "IAC Driver turned on: $(iac_name)"
      else
        warn "macOS accepted the change but no IAC port appeared."
        ports
        warn "Do it by hand: Audio MIDI Setup, Window > Show MIDI Studio,"
        warn "double-click IAC Driver, tick 'Device is online'."
      fi ;;
    absent*)
      bad "No IAC Driver on this Mac, which is unusual."
      warn "Open Audio MIDI Setup and look under Window > Show MIDI Studio." ;;
    *)
      warn "macOS would not let me change it from a script."
      warn "Do it by hand: Audio MIDI Setup, Window > Show MIDI Studio,"
      warn "double-click IAC Driver, tick 'Device is online'." ;;
  esac
fi

# ------------------------------------------------------------------ the audio
say "2. BlackHole (only needed to record the app's own synth)"

BH=/Library/Audio/Plug-Ins/HAL/BlackHole2ch.driver
if [ -d "$BH" ]; then
  ok "BlackHole 2ch is installed."
elif [ "$CHECK_ONLY" = 1 ]; then
  warn "BlackHole 2ch is not installed. Only needed for step 6 of SETUP.md."
else
  DO=$WANT_AUDIO
  if [ "$DO" = ask ]; then
    printf '  Install BlackHole 2ch? Only needed to bring the app%s own sound\n' "'"
    printf '  into Live as audio. The MIDI side works without it. [y/N] '
    read -r reply </dev/tty || reply=n
    case "$reply" in [yY]*) DO=yes ;; *) DO=no ;; esac
  fi
  if [ "$DO" = yes ]; then
    if command -v brew >/dev/null 2>&1; then
      echo "  Installing with Homebrew. It will ask for your password: the driver"
      echo "  goes into a system folder."
      if brew install --cask blackhole-2ch; then ok "BlackHole 2ch installed."
      else bad "Homebrew could not install it. See https://existential.audio/blackhole/"; fi
    else
      warn "Homebrew is not installed, so I cannot do this part."
      warn "Either install Homebrew (https://brew.sh) and run this again,"
      warn "or download BlackHole from https://existential.audio/blackhole/"
    fi
  else
    warn "Skipped."
  fi
fi

# ------------------------------------------------------------------- what is left
say "3. What is left, inside Live"

cat <<'TXT'
  These two live in Live's own preferences, so they are yours to set:

    Settings > Link, Tempo & MIDI > MIDI Ports
      Output Ports > IAC Driver (Bus 1)  ->  tick  Sync
      Input Ports  > IAC Driver (Bus 1)  ->  tick  Track

  Then in the app press "Ableton mode" once, and press play in Live.

  If you installed BlackHole and want the app's own sound in Live too:
    App:  MIDI / audio link  >  Send sound to  >  BlackHole 2ch
    Live: Settings > Audio > Audio Input Device > BlackHole 2ch
          (leave Audio Output Device on your own interface)
          Input Config > enable 1/2
          New audio track: Audio From Ext. In 1/2, Monitor In

  The full guide is in SETUP.md next to this script.
TXT

say "Done."
