# Several apps on one Ableton

The apps in this family can be open together, all following the same Live set.
Each one listens to Live's clock on the same IAC bus and plays on its own set
of MIDI channels. They never talk to each other; Live is the only clock.

## The channel plan

| Set | Melody | Chords | Bass | Second voice | Drums | Default for |
|---|---|---|---|---|---|---|
| **A** | 1 | 2 | 3 | 4 | 10 | protein-fold-music |
| **B** | 5 | 6 | 7 | 8 | 11 | i_follow_rivers |
| **C** | 12 | 13 | 14 | 15 | 16 | the third app |

Three apps fill the 16 channels of one bus. For a fourth, add **Bus 2** in the
IAC Driver, and in that app choose **Send notes on → Bus 2** in the Ableton
panel. It still follows Live on Bus 1, and all 16 channels are free again.

## Using it

1. In Live, the two switches of SETUP.md step 4, once: **Sync** on Output, and
   **Track** on Input, for the IAC bus. With a Bus 2, switch on Track for its
   Input too.
2. Open each app in Chrome or Edge, press **Ableton mode** in each, and click
   once anywhere in each page so the browser lets it run.
3. Pick a different set under **MIDI channels** in each app.
4. In Live, one MIDI track per voice: MIDI From the IAC bus, the channel from
   the table, Monitor In. Pick one channel per track, not "All Channels".
5. Press play in Live.

If two apps end up on the same channel, the MIDI channels box turns red and
the Ableton panel names the channel.

## What an app must do to join

- Follow Live's clock, start, stop and song position. Never send clock while following.
- Send every note, and every all-notes-off, only on its own five channels.
- Ignore notes coming back on the bus, its own and other apps'.
- Keep time when its window is hidden: Chrome slows page timers to once a
  second there, so run the scheduler from a worker timer and from the incoming clock.
- Prefix its saved settings. Pages opened from disk can share one storage area.

## What has not been tested

The channel sets, the clash warning and the timing in a throttled window were
all tested here against a simulated MIDI port. **None of it has been tried
against real Ableton Live on a real IAC bus.** The timing test could not make
Chrome report the page as hidden under automation, so it clamped the page's own
timers to one second instead, which is what Chrome does to a hidden tab.
