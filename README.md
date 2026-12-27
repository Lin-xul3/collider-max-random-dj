# COLLIDER: a Random DJ in Max/MSP/Jitter

A DJ made of dice. Chance decides which record comes next, where the needle lands, how two records are joined, and when to scratch, roll or play backwards. But everything happens on the beat.

![COLLIDER at work](assets/show.gif)

**[Watch it with sound](assets/show.mp4)** (30 seconds, recorded in Max)

| ![A collision](assets/event.jpg) | ![The dice are rolling](assets/odds.jpg) |
|---|---|

## Run it

1. Open `collider.maxpat` in **Max 9** (tested in 9.1.5 on macOS, Apple silicon). Only built-in objects are used.
2. Press **SPACE**. The dice do the rest.
3. Drop your own files or a folder on the picture, or press **L**. Tempo and beat are found automatically. Files in `tracks/` are always in the crate.

| Key | What it does |
|---|---|
| `SPACE` | play / pause |
| `D` | throw the dice: something happens on the next beat |
| `N` | another record, as soon as the bar allows it |
| `1` – `8` | one trick on purpose: scratch, roll, build, reverse, gate, filter, drop, jump |
| `A` | auto on / off |
| `Z` `X` | CHAOS down / up. 0 = a careful DJ who likes matching tempos and keys, 1 = pure chance |
| `S` | a new run |
| `←` `→` / `↑` `↓` | crossfader / volume |
| `L` `R` `P` `F` `H` | load, record, picture, full screen (`ESC` returns), hide the interface |

Take a record with the mouse and turn it to scratch. When you let go, the music continues where it would have been. Click a title to make it the next record.

## Read the records

The grooves are the music. One turn is one bar, and the needle moves inwards as the track goes on. Bright spokes are drums, dark rings are breaks, and the four large dots on the rim are the beats. Two beams read the grooves and meet in the middle. Every random decision is a collision there, drawn like particle tracks in a detector.

Before each decision, bars at the top show the odds. Then the dice roll.

Every show has a **RUN** number. The same number, crate and CHAOS give the same decisions, as long as nobody touches the records.

## How it works

There is one clock, counted in beats, and the position of each needle is a function of it: `position = offset + (beat − start) × samples per beat`. So two records are always in step. Scratch, roll, reverse, back-spin and brake are other functions of the same clock.

| File | Role |
|---|---|
| `collider.maxpat` | the patch. `Cmd-Alt-E` shows the engine room |
| `co_brain.js` | the dice: records, ways to join them, tricks |
| `collider.js` | decks, mouse, particle tracks, interface |
| `co_scan.js` | reads a record before it is played: tempo, grooves, energy |
| `co_scene.jxs`, `co_final.jxs`, `co_bloom_*.jxs`, `co_font.js` | the picture and the lettering |
| `source/*.genexpr` | the two `gen~` sound modules as plain text |
| `tracks/` | the eight records and `tracks.json` (title, tempo, key) |
| `tools/render_crate.cpp`, `tools/synth.h` | the synthesiser that made the records |
| `tools/build_patch.py` | builds the patch from the sources |

The crate holds eight original tracks, fully synthesised, no samples: Hadron, Boson, Strange Quark, Antimatter, Neutrino, Muon, Charm and Gluon (96 to 174 BPM).

Every control is also a message to `[send collider]`, for example `play`, `dice scratch`, `next backspin`, `chaos 0.8`, `run 4821`. If [HOLOCHORD](https://github.com/Lin-xul3/holochord-max-midi-keyboard), the keyboard, is open at the same time, it follows this beat and key.

## Tested

The random logic, the scanner and the audio engine were also run outside Max, faster than real time: 50 minutes of shows with different runs and CHAOS settings, without a gap.

## Limits

- Tempo detection expects a steady beat and may report half or double the tempo. You can write the right one into `tracks/tracks.json`.
- When a record is sped up or slowed down to match another, its pitch changes too, as on real turntables.
- Windows is not tested.

## License

MIT, for the code and the eight tracks.
