# SAVE-IMAGE-REMAINDER-3 - Sound sessions that move a front-end frame

## Assignment

- Status: **accepted in part** (tier 1, #108) 27 December 2026; claimed 26 December 2026 21:21 UTC on main `487c6437`, on the user's instruction
  ("Start it"). Queued 13 November 2026 by [SAVE-IMAGE-REMAINDER-2](SAVE-IMAGE-REMAINDER-2.md)
  ([R-0119](../docs/research/R-0119-save-image-remainder-2.md), items 4 and 5). Claude Code desktop
  app, Claude Opus 5.6 (`claude-opus-5-6`): the primary captures, implements and integrates; a fresh
  subagent reviews. Run under [D-0013](../docs/decisions/D-0013-task-time-and-disk-budget.md).
  Usage at the claim: 5-hour 4%, weekly 1%.
- Branch `task/save-image-remainder-3` in `.worktrees/save-image-remainder-3`; evidence in main
  `local/evidence/save-image-remainder-3/`.
- Task provider: Anthropic.
- Milestone: M4. Review tier: **1**. It would change when a race and a menu loop start, and a
  record a later boot reads. It also needs a decision record.

[R-0119](../docs/research/R-0119-save-image-remainder-2.md) leaves two items open. In both, a sound
session's upload ends late enough in its frame to move the next screen a frame, and native's front
end does not see it.

1. **The race start on HUNTER's preloaded tours** (R-0119 item 5, R-0117 item 1).
   - The cause is found. The warm boot's skipped defaults work changes the sound processor's phase.
     The upload's polls then end 2,256 master clocks before the frame's end, and the race setup's
     5,214-clock tail misses the frame wait.
   - Native's own sound model (`race_audio_runner` with the run's image) predicts the original's
     race start on all 527 track_reference runs (`check_audio_starts.sh`). R-0077's table, which
     the front end uses (D-0010), is right on 484.
   - In play the difference reaches saved records a later boot reads:
     - the personal bests on `c175`, `c177`, `c210`, `c220` (`$085F`/`$085B`);
     - `$1116` on `c209`, `c217`, `c218`, `c272`.
   - **The work:**
     - decide, in a decision record amending D-0010, whether the front end's race start may
       follow the sound model's session end;
     - if so, run the title/menu CPU model and the sound processor beside the front end in the
       app (with `--no-audio` too) and in `front_end_runner` (measured: about 1.8 s of CPU per
       1,400 frames);
     - take the start as the frame after the polls' frame, plus one when fewer than 5,214 clocks
       are left.
   - The rule's tail is measured on one run (`c175`). Measure it on a few tracks before relying on
     it.
2. **The league's continue screen a frame late** (R-0119 item 4).
   - On `c029`, `c032`, `g069`, `c100` and `c101` the original's title-return session after the
     podium (`$80:A0F7`) runs about 31,000 master clocks longer than on the other 11 corpus routes
     that reach the screen. Everything after it moves a frame, among it the hidden markers' step
     `$10A7` for the rest of the run.
   - Native's sound model, fed native's cues, gives the same session end on `c032` and `g066`,
     whose original sessions differ.
   - **The work:** find what differs before the request (the CPU work around it, or the sound
     processor's state after the anchored scenes), with the original's port writes captured on
     `c032` and `g066`.

Evidence and tools: main `local/evidence/save-image-remainder-2/` (`audio_starts.py`,
`audio-starts.json`, `ends.py`, `vtrace.py`, `traces/`).

Outcome: the race start and the continue screen's frame equal to the original's on the corpus by a
native model, or a recorded decision why not.

## Results

[R-0120](../docs/research/R-0120-first-race-start.md) holds the findings, and
[D-0010's amendment](../docs/decisions/D-0010-frame-anchored-sound-commands.md) the decision.

- **Item 1: fixed for the first race after power-on.**
  - Its start follows native's sound model, in `front_end_runner` and in the app with sound.
  - All 527 track_reference runs start on the capture's frame (484 before).
  - The original was captured on 498 other timings of 23 routes (2P, VS, league and an OPTIONS visit
    among them): 488 equal, 412 by the table.
  - The tail was measured on 11 tracks. The rule holds on all 498 with the original's session end.
  - Later races keep the table: right on 157 of 160, the model on 153.
- **Item 1, `--no-audio`: left on the table.** The app then waits no loading frames, so there is no
  power-on timeline to be a frame off. This narrows the task's text.
- **Item 2: explained, not reproduced (recorded decision).** The podium's score restart waits for
  the next pass of the CPU's sound queue when the driver answers about 1,300 clocks later, and the
  timer grid it sets moves the next session's end. Native's podium sessions end 12,000-56,000 clocks
  off, so the outcome cannot follow from the model.
- **Found:** the app stops when a 2P or VS race starts on most race tracks, on main too. Queued as
  [APP-SPLIT-RACE-REDRAW](APP-SPLIT-RACE-REDRAW.md).

## Checks

- `ctest` on lab-debug: 41 of 41. clang-tidy: no finding in the changed `src/core` files. GCC 13.3
  with CI's warnings, plain and sanitized: the changed sources compile (`gcc.out` lists them).
- `check_first_starts.sh`, `check_app_starts.sh` (31 runs): PASS. SAVE-IMAGE-REMAINDER-2's `check_image.sh`:
  PASS, unchanged (its runs are given the captures' starts).
- SAVE-IMAGE-REMAINDER's `check_race_starts.sh` pins the table's 43 misses, so it now fails by
  design. `check_first_starts.sh` replaces it.

## Review

**Round 1** (fresh Claude Opus 5.6 subagent, 51 min, head `e4c85c62`): accept, four findings, none
blocking. [The report](https://github.com/malmazuke/unirally-reconstruction/pull/108#pullrequestreview-6518038494)
is on the PR. On 255 withheld timings native equals the original on 254 (main: 248).

1. The app check could not see a lost `shift_race_start`. **Fixed:** two runs go on through a quit
   and a second race.
2. The runner's replay did not drop opposing directions. **Fixed:** `rocker_pad_word`, shared with
   the app's audio stream; the reviewer's Up+Down case is in the app check.
3. The app had no bound on the shift. **Fixed:** `first_race_start_shift`, shared by both programs,
   ignores one of more than 2 frames.
4. A range in R-0120. **Fixed.**

## Handoff

- Evidence and tools: main `local/evidence/save-image-remainder-3/`; the pre-merge steps are in its
  `checks.list`.
- Next: [APP-SPLIT-RACE-REDRAW](APP-SPLIT-RACE-REDRAW.md).

## Closeout (coordinator)

- Review round 2 (same reviewer, 13 min, head `dbcf4536`): accept, all four findings closed, each
  confirmed by a mutation or a rerun. [The report](https://github.com/malmazuke/unirally-reconstruction/pull/108#pullrequestreview-6518190591)
  notes one optional case not added: a unit test at a shift of 3 frames, to pin the bound itself.
- Gates (D-0012) on `dbcf4536`, TMPDIR `/private/tmp/sir3g`:
  - A first run is void. `build-base` failed in its first second, because Xcode had moved from 26.1.1
    to 27.0.0 and `.worktrees/gates-base` was still configured for the removed compiler. The runner
    went on for about four hours without main's binaries. None of its results is used.
    `cmake --fresh` on that tree's three presets fixed it.
  - `gates-1` (4 h 45 min): `status=passed`. 105 steps same-as-main, 20 passed, 105 against the
    original, 15 skipped; the three task checks PASS. The replay's 142 differing cases are all in the
    previous task's own check slots; no step that reads them changed.
  - **Limit found:** the gate runner should stop when `build-base` fails.
- CI on `dbcf4536`: Ubuntu and macOS pass. The macOS job's first attempt got no runner and was rerun.
- **Accepted in part:** item 1 is done for the first race; item 2 is explained and left.
- Time: claim 21:21 UTC on 26 December, gates finished by 09:18 UTC on 27 December: about 12 h, over
  D-0013's 6 hours. The void gate run took about 4 h of it and the second 4 h 45 min.
- At merge, SAVE-IMAGE-REMAINDER's `check_race_starts.sh` stays failing by design (Checks, above).
