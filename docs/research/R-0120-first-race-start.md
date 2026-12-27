# R-0120 - The first race's start, and the league's late continue screen

Status: research result and native change ([SAVE-IMAGE-REMAINDER-3](../../tasks/SAVE-IMAGE-REMAINDER-3.md)),
27 December 2026, on main `487c6437`. PAL ROM SHA-256
`a1105819d48c04d680c8292bbfa9abbce05224f1bc231afd66af43b7e0a1fd4e`, reference core bsnes `7d5aa1e6`
(patched, Strict); the port and driver events come from the instrumented core
`local/evidence/audio-title-menu/observation-core-v5.dylib`. Evidence in main
`local/evidence/save-image-remainder-3/`.

Tags: **[L]** the static map's listing; **[C]** a capture of the original made for this task;
**[N]** native's own models run as a measurement; **[R]** an accepted record.

## Question and answer

[R-0119](R-0119-save-image-remainder-2.md) left two screens that a sound session can move by a frame.

| Item | Result |
| --- | --- |
| 1. The first race's start | **Fixed for the first race after power-on.** It follows native's sound model (D-0010's amendment). All 527 corpus runs start on the capture's frame (484 before), and 488 of 498 fresh timings (412 before). |
| 2. The league's continue screen a frame late | **Explained, not reproduced.** The podium's score restart meets an earlier or a later pass of the CPU's sound queue. The deciding margin is about 1,300 clocks; native's podium sessions end 12,000-56,000 clocks off. |

## Item 1: the first race's start

### The rule [C]

The race's sound session ends at its last poll (`$83:CBF2`). The setup after it (the tail) runs to the
race's frame wait (`$00:8587`), and the first update is the frame after the one the tail ends in.

- Where the session ends near a frame's end, the tail is 5,538-5,594 master clocks on the ordinary
  one-player tours, 5,174-5,214 on HUNTER and 5,152-5,192 in two-view races.
- Native uses one value, 5,554: the 380 clocks between them are below the model's own error. With the
  original's own session end, this rule gives the original's start on all 498 timings below.

### Why no table is enough [N, C]

All 527 corpus runs press Start on the same frames (300, 620, 750), so they hold about 45 distinct
sessions. `shift_sweep.py` moves the menu presses by 0 to 39 frames. The session's end then moves over
71,000-87,000 clocks for the same track and song, because the driver answers the stop request on its
own timer grid. A track whose end lies near a frame's end starts on either of two frames.

### The original on the same timings [C]

`orig_starts.py` captured 498 timings; `runner_starts.py` compares them (`expected-starts.txt`).

| Set | Routes | Timings | Native now | The table |
| --- | --- | --- | --- | --- |
| `orig-start` | tracks 0, 8, 14, 18, 41, 43 | 192 | 185 | 135 |
| `orig-holdout` | tracks 1, 17, 26, 35, 39, 41, 43 | 140 | 137 | 117 |
| `orig-modes` | 2P, VS and a league first race; tracks 0, 1, 2, 4, 11, 22, 25, 34 | 150 | 150 | 144 |
| `orig-options` | a visit to OPTIONS first; tracks 0, 1 | 16 | 16 | 16 |

`orig-holdout`, `orig-modes` and `orig-options` were captured after the rule and its constant were
chosen. The model's session end is within 6,700 clocks of the original's on 459 timings and
about a whole timer period (69,000-80,000) away on 39, where the anchored request falls on the other
side of a pulse. Four of the ten misses are of the second kind.

### Later races [C, N]

On races 2-6 of a run (`later_races.py`: tracks 0, 8, 14 and 18, 8 shifts, 160 races) the table is
right on 157 and the model on 153, with ends up to 66,000 clocks off. They keep the table.

### In the program

- `first_race_start.cpp` holds the rule and a silent replay of the front end's frames from power-on.
  `front_end_runner` uses the replay at the first race, unless `--race-initialization` gives a start.
- The app's audio thread already runs the model. It finishes the session long before the race is due,
  and the app takes the start from it five loading frames before the table's.
- `FrontEndState::race_start_shift` carries the difference, so the loading frames, the sound cues and
  the initialization frame follow together. The load request does not move.
- An idle demo, or a visit to HUNTER's credits (they end in the title's session), comes first in the
  sound's order; a race after either keeps the table.

**The app equals the runner** on the cue log, the race and one-player timelines and every picture's
digest, on 31 runs, 13 of them off the table (`check_app_starts.sh`). Two go on through a quit and a
second race, and one holds Up with Down in the main menu, which a pad's rocker cannot report.

**Review 1's withheld captures** (`review-1/`): 255 other timings, 180 of them from saved images with
another song counter. 254 start on the original's frame, against 248 by the table.

## Item 2: the league's continue screen a frame late [C, L]

`c032` and `g066` have the same pads and differ in one league byte. `spc_events.py` captured every
port and driver write from the podium's session to the title's.

1. The podium's driver starts 1,004 clocks later on `c032` (94 ticks of the sound processor).
2. The podium polls the CPU's sound queue (`$82:8035`) in short passes, one a frame (R-0099). On
   `g066` the first pass sends all four commands. On `c032` the driver acknowledges the third 1,278
   clocks later, the pass has ended, and the fourth (81/02, which restarts the score) waits a frame.
3. The restart sets the driver's timer 2 again (`$04BD-04C6`), so its pulses fall about 3,000 ticks
   apart on the two routes for the rest of the podium.
4. The title's session asks the driver to stop on the same clock on both. The driver lowers the volume
   by 8 a pulse, 16 pulses, so the grid's offset passes to the reply: 30,634 clocks later on `c032`.
   The session's end crosses a frame's end, and everything after it moves a frame.

**All 16 routes that reach the screen** (`podium_restart.py`): the restart waits a frame on `c029`,
`c030`, `c032`, `g069` and `g070`, and three of those are late. `c100` and `c101` take the restart at
once and are late because their press leaves the podium one and two frames later, at another point of
the same grid.

**Why native does not follow it.** The pass is about 4,400 clocks long and the outcome turns on about
1,300 of them. Native's podium session ends 55,000-56,000 clocks after the original's on `c032` and
`g066` and 12,000 after it on `c029`, because the scenes before it are anchored (D-0010). Whether the
restart meets the pass is then chance. A frame's constant for a route would be a captured timing used
as an input, which D-0009 excludes. Reproducing it needs exact CPU timing from the first race on. The
effect stays as R-0119 describes it: the hidden markers' step is one off until PICK TRACK clears it.

## Found on the way

The app stops ("split race state requires native ZOOM ZOO, local DRAGSTER, ...") when a 2P or VS race
starts on a race track other than 0 and 1. Main does the same. Queued as
[APP-SPLIT-RACE-REDRAW](../../tasks/APP-SPLIT-RACE-REDRAW.md).

## Reproduce

```bash
H=local/evidence/save-image-remainder-3; R=build/lab-release/src/core/front_end_runner
zsh $H/check_first_starts.sh OUT      # the 527 corpus runs and the 498 timings, about 4 min
zsh $H/check_app_starts.sh OUT        # the app against the runner, about 5 min
python3 $H/shift_sweep.py SWEEP.json 0:32 1 c175 && python3 $H/orig_starts.py SWEEP.json OUT.json 8
python3 $H/spc_events.py c032 11418 12208 c032.bin   # 490 MB; then spc_phase.py, spc_handshake.py
python3 $H/podium_restart.py OUT.json                # item 2 on the 16 routes, about 3 min
```
