# Setting up

Everything the app needs on a Mac, in order. Steps 1 and 2 are all you need to
make sound. Steps 3 to 5 are for Ableton Live. Step 6 is optional.

There is a script that does the Mac side for you: see
[Doing it with one command](#doing-it-with-one-command) at the end.

---

## What you need

| | |
|---|---|
| macOS | Any recent version |
| A browser | **Chrome or Edge.** Firefox and Safari will play the app but have no Web MIDI, so Ableton mode will not appear |
| Ableton Live | Only for steps 3 to 6 |
| BlackHole | Only for step 6 |

Nothing is installed to run the app itself, and nothing is sent anywhere. Every
file it uses sits in this folder.

---

## 1. Open the app

```
git clone https://github.com/michaelsedbon/protein-fold-music.git
cd protein-fold-music
open -a "Google Chrome" index.html
```

Double-clicking `index.html` works too, as long as Chrome is your default
browser. It runs straight from the file, offline — no server, no account.

The first time, Chrome asks to allow MIDI. Say yes, or Ableton mode stays
hidden. If you dismissed it by accident, click the icon at the left of the
address bar and allow it there.

> Opening the app inside Claude works for listening and exploring, but the chat
> frame does not get MIDI access, so no Ableton mode. Use the downloaded copy
> for anything involving Live.

---

## 2. One MIDI cable

macOS has a built-in virtual MIDI cable called the IAC Driver. It is off by
default.

1. Open **Audio MIDI Setup** (Applications → Utilities)
2. Menu **Window → Show MIDI Studio**
3. Double-click **IAC Driver**
4. Tick **Device is online**

One bus is enough. Leave it as **Bus 1**.

This single cable carries both directions: Live's clock coming in, the app's
notes going out. The app ignores its own notes coming back, and Live ignores
its own clock, so nothing loops.

---

## 3. Ableton mode

In the app, press **Ableton mode** — top right of the transport, under `I/O`.
It blinks red until it is on.

That one press sets up everything on the app's side: it finds the port, listens
there for Live's transport, and sends its notes back down the same cable. It
remembers the port, so next time it reconnects by itself.

The panel that opens shows a beat dot and a status line. Read that line — it is
the fastest way to see what is wrong:

| The line says | What it means |
|---|---|
| `waiting for Ableton on …` | Set up, nothing arriving yet |
| `nothing arriving on … switch on Sync for Output: …` | Live is not sending clock. Do step 4 |
| `Ableton is here, stopped, at 120 BPM` | The cable works. Press play in Live |
| `following Ableton at 120 BPM` | Working |
| `Ableton is playing — click anywhere on this page` | Chrome is holding the audio back. One click frees it |
| `Ableton went quiet` | Live stopped sending. Is it still open? |

If the **Port** dropdown in that panel names the wrong port — a Network Session
instead of the IAC bus, say — change it there and it reconnects at once.

---

## 4. Two switches in Live

**Settings → Link, Tempo & MIDI**, scroll to the **MIDI Ports** list. The ports
come in two groups, Input and Output. Turn on:

| Group | Port | Column |
|---|---|---|
| **Output Ports** | IAC Driver (Bus 1) | **Sync** |
| **Input Ports** | IAC Driver (Bus 1) | **Track** |

Sync on the Output row is what sends Live's clock to the app. Track on the
Input row is what lets the app's notes into Live. They are different directions
— you need both, and only these two.

Leave **Sync off** on the Input row. Live does not need to sync to itself, and
turning it on can confuse it.

That is the whole setup. From now on, just press play in Live.

---

## 5. Hearing it

The app sends on five MIDI channels:

| Channel | Voice |
|---|---|
| 1 | Melody — one note per residue |
| 2 | Chords — residues that touch in the fold |
| 3 | Bass — roots on helices, fifths on strands |
| 4 | Second protein, in the fold comparison view |
| 10 | Drums — kick 36, snare 38, clap 39, closed hat 42, open hat 46 |

For each voice you want to hear, add a MIDI track in Live:

- **MIDI From**: IAC Driver (Bus 1)
- The channel below it: **1** for the melody, **2**, **3**, **4** or **10**
- **Monitor**: In
- Drop an instrument on it (a drum rack on channel 10)

Arm the track to record what arrives.

**Press "App sound off"** in the app — next to Ableton mode — once Live is
making the sound. It silences the app's own synth while the MIDI keeps flowing,
so you are not hearing two versions at once. It goes red when off, and the
setting is remembered.

### If you hear nothing at all

Check Live's **Settings → Audio → Audio Output Device** first. If it says
MacBook Pro Speakers and you are listening on an interface, that is your
answer. Switch it, then open **Output Config** and make sure **1/2 is enabled**
— Live meters happily into a disabled pair, which looks exactly like a MIDI
problem but is not. The **Test Tone** switch at the bottom of that page settles
it in one click.

---

## 6. The app's own sound in Live (optional)

Steps 1 to 5 give Live the notes, and Live's instruments make the sound. If you
also want the app's own synth — the detuned saws, the filter envelope, the
reverb and delay — it has to travel as audio, and audio cannot move between
applications on its own. A virtual audio device carries it.

**Install BlackHole 2ch:**

```
brew install --cask blackhole-2ch
```

Then quit and reopen Chrome, or it will not see the new device.

**In the app:** open **MIDI / audio link**, then **Send sound to → BlackHole
2ch**. Only the app moves — the rest of your Mac keeps playing through your
usual output. (Chrome asks for microphone permission the first time; it needs
that to be allowed to name audio devices. Nothing is recorded.)

**In Live, Settings → Audio:**

- **Audio Input Device → BlackHole 2ch**
- **Audio Output Device → leave it on your own interface**
- **Input Config → enable 1/2**

Live on macOS lets the input and output devices differ, so no aggregate device
is needed.

**Then one audio track:** Audio From **Ext. In**, channel **1/2**, Monitor
**In**, Audio To **Main**. The app now appears on that track — effects work on
it, and arming the track records it.

> **BlackHole will not appear in the track's Audio From list, and should not.**
> Live picks the input device once, globally, in Settings → Audio. A track only
> chooses *which channels of it* to take. So **Ext. In is BlackHole**, once the
> Audio Input Device is set to it. If the channel dropdown underneath is empty,
> the pair is not enabled: click **Configure…** in that same list, or Input
> Config in Settings → Audio, and tick **1/2**.

### If you also need a real input

Live has one input device at a time, so setting it to BlackHole takes your
audio interface away — no microphone, no guitar, no line in. To keep both, join
them into one device:

1. **Audio MIDI Setup** → the **+** at the bottom left → **Create Aggregate
   Device**
2. Tick both your interface and **BlackHole 2ch**
3. Set your interface as the **Clock Source**, and tick **Drift Correction** on
   BlackHole (the one that is not the clock)
4. Note the order of the list. It decides the channel numbers: a 2-in interface
   listed first takes 1/2, and BlackHole becomes **3/4**

Then in Live: **Audio Input Device → the aggregate device**, Input Config →
enable both pairs. Your interface arrives on 1/2 and this app on 3/4.

Both devices must run at the **same sample rate** or the aggregate will not
work — set them to match in Audio MIDI Setup before you build it, and set Live
to the same rate.

Make sure **App sound** is back **on**, or there is nothing to capture.

Monitoring adds one buffer of delay (about 14 ms at 512 samples), so the
captured audio sits slightly behind Live's instruments. Nudge the clip earlier
afterwards, or drop the buffer to 128 while recording.

A nice thing this unlocks: run both at once. The MIDI plays Live's instruments
while the app's own synth comes in on the audio track — same protein, two
voices, blend to taste.

---

## Doing it with one command

```
./tools/mac-setup.sh
```

It turns the IAC Driver on, installs BlackHole if you want it, checks that both
worked, and prints what is left. The two switches inside Live are the only part
it cannot do — Live stores those in its own preferences, and editing those
behind its back is a good way to lose a set of settings.

Run it with `--check` to look without changing anything.

---

## MIDI channels, and several apps at once

This app and its siblings can all be open together, following the same Live
set on the same IAC bus. Live is the only clock; the apps never talk to each
other. What keeps them apart is the channel each one plays on.

**MIDI channels** sits next to Ableton mode in the transport. The order is
melody, chords, bass, second protein, drums.

| Set | Melody | Chords | Bass | Second voice | Drums | Default for |
|---|---|---|---|---|---|---|
| **A** | 1 | 2 | 3 | 4 | 10 | **this app** |
| **B** | 5 | 6 | 7 | 8 | 11 | i_follow_rivers |
| **C** | 12 | 13 | 14 | 15 | 16 | a third app |

There is also **All on 1** to **All on 16**, for a single instrument taking
everything, and **Custom**. Custom gives each voice its own menu in the
Ableton panel; changing any one of those switches the set to Custom.

Three apps fill the 16 channels of one bus. For a fourth, add **Bus 2** in the
IAC Driver, and in that app choose **Send notes on → Bus 2** in the Ableton
panel. It still follows Live on Bus 1, and all 16 channels are free again.

### Running several

1. The two switches of step 4, once: **Sync** on the Output row and **Track**
   on the Input row for the IAC bus. With a Bus 2, switch on Track for its
   Input too.
2. Open each app in Chrome or Edge, press **Ableton mode** in each, and click
   once anywhere in each page so the browser lets it make sound.
3. Give each app a different set under **MIDI channels**.
4. In Live, one MIDI track per voice: MIDI From the IAC bus, the channel from
   the table, Monitor **In**. Pick one channel per track, not All Channels.
5. Press play in Live.

The setting is kept per window as well as per browser, so two windows of this
app can hold different sets. If two apps end up on the same channel, the MIDI
channels box turns red and the Ableton panel names the channel: that warning
comes from hearing a note on one of our channels that we did not send.

**A hidden window keeps time.** Chrome slows a background tab's timers to once
a second, which would drag every note behind the beat. The scheduler runs from
a worker timer and from each clock message Live sends, neither of which Chrome
slows, so you can leave the app behind Live and it stays on the grid.

---

## Cues and favourites

**Cues mark stretches on a protein.** Each protein keeps its own eight, and
they come back whenever you load it — cue 3 on rhodopsin and cue 3 on a kinase
are different places. Loop a stretch (shift-drag the top strip of the score),
then press **Save cue** or **Shift** and a digit. Keys **1**–**8** loop them
back, and shift-clicking a square clears it.

A cue holds the stretch and nothing else, so pressing one moves the loop and
leaves your scale, tempo, note value and synth exactly where they were. An
evolved variant inherits the cues of the protein it came from, since the
residue numbering is the same.

**Favourites are proteins**, not places in them, so they are not tied to any
one protein. The star beside the name adds one.

Both live in the browser, which keeps them for one site on one machine — the
copy you open from a file and the copy on the web each have their own. The
**Saved** tab can write every protein's cues and all your favourites to
`protein-fold-music-saves.json` and read them back, adding to what is there or
replacing it. Loading the same file twice adds nothing the second time.

---

## Troubleshooting

**The Ableton mode button is not there.** It only appears when the browser
grants MIDI. You are in Firefox or Safari, or inside the Claude chat frame, or
Chrome's MIDI permission was refused.

**No MIDI port offered.** The IAC Driver is still offline. Step 2.

**It picked a Network Session instead of the IAC bus.** Use the Port dropdown
in the Ableton panel. The app prefers an IAC bus, but if yours is named
unusually it may guess wrong.

**Live meters but there is no sound.** Live's audio output device. See the end
of step 5.

**Notes arrive but are all on one instrument.** The MIDI track is set to All
Channels. Set it to 1, 2, 3, 4 or 10 — one track per voice.

**Drums land on wrong sounds.** Channel 10 uses General MIDI numbering. A drum
rack maps C1 to 36 by default, which is the kick. Live's own racks mostly
follow this.

**The tempo drifts.** The app follows Live's clock and corrects as it goes, so
a beat or two of settling at the start is normal. If it never settles, Live is
probably syncing to the same port it sends on — turn Sync off on the Input row.

**It stopped following after I closed Live.** The app keeps the port. Reopen
Live and press play; it picks up again. The status line tells you when the
clock comes back.
