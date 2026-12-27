# Next session

**25 October 2026: GATES-AGAINST-MAIN is accepted (tier 1, #84) and integrated by merge commit.**
Pre-merge gates are one runner, `python3 -m tools.unirally_lab.gates run`
([D-0012](../docs/decisions/D-0012-selective-gates-against-main.md)); each task's `gates.sh` and the
appending of earlier tasks' `checks.sh` stop.
- **It selects** the steps a change can affect: from ninja's recorded inputs per binary, the pack,
  CMake commands, build-wide files and the tooling the checks import.
- **It compares with main.** Every check against the original that drives `front_end_runner`
  runs only where its own recorded invocations (the corpus, `local/gates/corpus/`), replayed
  through main's runner and the candidate's, differ in an output it reads. It then runs on main as
  well, and a different result fails the run until the task lists it as expected.
- **It stores no picture.** The runner's digests of the file bytes stream through pipes. Each step
  has a capped temp directory, and steps run in parallel lanes with the synthetic suite alone.
- **The eleven frozen race gates** check the contract's frozen digest of the original's rows.

Results: RECORD-SCREENS' change took 34.3 min (serially 5 h 17 min) and PODIUM-AUDIO's 43.6 min
(4 h 32 min), each under 4 GB of temp; a full run against the original takes 83 min. Every one of
seven planted regressions, four of them the reviewer's, ends in a failed run. The review took four
rounds (11, 7, 1 and 2 findings).

Recorded limits:
- a full run with `--record` is due before milestones, after every fifth merged task, and when a
  check script changes;
- capture manifests are outside the corpus fingerprint;
- the frozen gates' memory captures (14.3 GB) can go under D-0011.

[GATES-AGAINST-MAIN](./GATES-AGAINST-MAIN.md) holds the detail.

**27 December 2026: SAVE-IMAGE-REMAINDER-3 is accepted in part (tier 1, #108) and integrated by merge
commit.** [R-0120](../docs/research/R-0120-first-race-start.md) moves the first race after power-on to the frame the original starts it on:
- **The rule:** the start follows the end of the race's sound upload, which depends on the running
  sound driver's state. Native asks its own sound model for this one race (D-0010's amendment): the
  app through its audio thread, `front_end_runner` by a silent replay of the menus.
- **Measured:** 527 of 527 corpus starts (484 before), and 488 of 498 other captured timings (412 by
  the table). The review's 255 withheld timings: 254 (248 before).
- **Open:** later races and `--no-audio` keep R-0077's table (right on 157 of 160 later races). The
  league continue screen a frame late is explained and left: native's podium sessions are 12,000 to
  56,000 clocks off, and the effect turns on about 1,300.
- **Found:** the app stops when a 2P or VS race starts on most race tracks, queued as
  [APP-SPLIT-RACE-REDRAW](./APP-SPLIT-RACE-REDRAW.md). The gate runner carries on when its build of main fails
  ([the task record](./SAVE-IMAGE-REMAINDER-3.md) has the case).

**13 November 2026: SAVE-IMAGE-REMAINDER-2 is accepted in part (tier 1, #107) and integrated by merge
commit.** [R-0119](../docs/research/R-0119-save-image-remainder-2.md) settles three of the five differences R-0117 left in the saved
image:
- **Menus choose before they move:** OPTIONS, the league slots and RECORDS leave with the entry the
  arrow is on when an exit button and a direction come together (`$80:B983-B99E`); native moved
  first. Fixes the fuzz route `c385` and the league slots' Select-with-Y press.
- **The league editor's tail:** the last marker's two characters stay at `$00E1-00E2`
  (`$80:9D66-9D6A`), so a short league name saves the original's bytes after its terminator (`c039`).
- **The saved marker step is a word** (`$77:10A7`, `$80:EB28-EB32`): a saved step of 14 or more
  counts down as the original's does; six warm boots are equal at every frame.
- **Open:** HUNTER's preloaded race starting a frame early (native's sound model predicts the
  original on all 527 runs, but the front end may not consult it under D-0010) and the league
  continue screen a frame late after a longer title-return sound session. Both are queued as
  [SAVE-IMAGE-REMAINDER-3](./SAVE-IMAGE-REMAINDER-3.md).

**13 November 2026: OPPONENT-POSE-BOUNDS is accepted (tier 1, #106) and integrated by merge commit.**
R-0118 removes native's two reads past a table in a race against a computer opponent (rider 16 and
up), which a bounds-checked build (as on Linux) aborted on:
- **Colour maths:** the original's per-rider table (`$82:D4DC`) holds the 16 riders only, and the
  lower view uses the second rider's entry only in a two-view race (`$82:D5BE-D5CC`, `$0750` bit 3).
  Native now does the same; no picture changes.
- **Result row:** the one-run result skips a computer opponent's row (`$80:D011-D014`). Native
  printed a fifth row (OAM markers and colours; in a league it read a best time past the array).
  The result screen's OAM now equals new captures of the original on every frame.
- **Checks:** a libc++-hardened runner runs every corpus case without an abort (main's aborts on
  1,238 of 1,924); unit tests on computer opponents and the row skip.
- **Time:** about 5 h 25 min from claim to merge. Review one round (1 should-fix, 4 notes, all
  addressed). Gates: 98 steps same as main; 5 read as expected changes (front-end stdout, and three
  checks' OAM moving toward the original).
[R-0118](../docs/research/R-0118-opponent-pose-bounds.md) and [OPPONENT-POSE-BOUNDS](./OPPONENT-POSE-BOUNDS.md) hold the detail.

**12 November 2026: SAVE-IMAGE-REMAINDER is accepted (tier 1, #105) and integrated by merge commit.**
R-0117 closes most of the saved image's differences R-0111 left (the cartridge RAM a later boot reads):
- **Native change:** the endings' counter `$77:10A7` is stored in the image at the original's nine
  store sites (`$83:B649` on); after DEFINE PLAYER's warning the keyboard buffer's tail keeps the
  warned rider's name (`$80:C603`, `$80:9B2F`); the league table leaves on any button except Y or X
  (`$80:A688`, `$80:B74A`), so `organic-full-tour` reaches the podium 659 frames earlier, as the
  original does. 7 routes become equal; differing write frames drop from 13,986 to 11,879.
- **The four hunter-effects personal bests** come from native starting HUNTER's preloaded races a
  frame early (R-0077's loading table, D-0010). The comparison now takes the captures' race starts;
  in play the difference stays and can reach a save (8 routes), queued.
- **Unread:** `$016C`/`$022E` (no reachable reader) and `$0744-074B` (rewritten by every race setup
  before any read), shown with perturbed boots.
- **Open**, queued as SAVE-IMAGE-REMAINDER-2 (tier 1): the early race start in play, a fuzz route's
  menu divergence, the league editor's buffer tail, a saved marker step of 14 or more, and marker
  timing of 1-5 frames on three routes.
- **Time:** about 4 h 50 min from claim to merge. Review one round (1 should-fix, 6 notes, all
  addressed). Gates: 101 steps same as main; 2 read as expected changes (`organic-full-tour` only,
  equal up to the table's exit).
[R-0117](../docs/research/R-0117-save-image-remainder.md) and [SAVE-IMAGE-REMAINDER](./SAVE-IMAGE-REMAINDER.md) hold the detail.

**12 November 2026: PICTURE-RESIDUALS is accepted (tier 2, #104) and integrated by merge commit.**
R-0116 measures again, on main, the pictures earlier records left different from the original's
(R-0109 item 7):
- **Already equal (4):** the three league pictures at the frozen 14-pixel limit (59 of 59 at 0),
  NOW PLAYING's arrow and icons, the result icons and slides, the GO letters at update 272.
- **Native change (`presentation.cpp`):** a one-view idle demo's HUD and caption are flat ink
  (`$212D` = 0); the lower view's edges follow `$82:B07E-B153`; the front object's priority alone
  decides against BG1; track 42's two-view NEON takes colours 0-95 from the set `$82:DC12` picks
  (`$83:9E1A`). The demos' 4,974 every-frame pictures, `zzap`'s 6,074 and the league windows' race
  pictures are now equal, but three 8-pixel moments.
- **Open**, queued as PICTURE-RESIDUALS-REMAINDER (tier 2): an upper-view object at the split's left
  edge (3 windows, 8 pixels each), line 113 under wobble mode's mosaic (14 pictures, one row), and a
  VS NEON capture.
- **Time:** about 7 h 50 min from claim to merge, over D-0013's 6 hours by the gates. Review one
  round (2 should-fixes, 8 notes; one kept with a reason). Gates: 87 steps same as main; 16 read
  as expected changes (`two-pad`, `idle-demo`, `checks4`, 13 league tours), each with more pictures
  equal to the original and nothing else different.
[R-0116](../docs/research/R-0116-picture-residuals.md) and [PICTURE-RESIDUALS](./PICTURE-RESIDUALS.md) hold the detail.

**11 November 2026: CPU-CYCLE-TIMING is accepted (tier 1, #103) and integrated by merge commit.**
R-0115 asks whether native can place the race and menu effects that depend on the CPU's cycle
count (R-0109 item 6):
- **The multiply hit by HDMA cannot be placed.** In DOWNER's two-view races and track 41's landing
  against ANTI-UNI, the split's HDMA write lands between `$81:B67C`'s two M7A stores. A hit needs
  the race update's clock to about 15 clocks after 150,000-270,000 clocks of work, and the race's
  frame start depends on the previous frame's exact clock (`$82:D4A0-D4A2`): only a cycle-by-cycle
  65816 would place it. No change.
- **Native change:** TRACK RECORDS' grid halves now stop where the original's print stands at the
  frame's end, from a cost model of the print counted from native's state (`menu_overruns.cpp`,
  `track_records.cpp`). 15 of 16 traced prints are placed, and 7 of 8 on three layouts the
  reviewer built; the misses are inside a menu frame's start spread of about 500 clocks (where
  vblank finds the frame wait's sound poll), which native cannot know.
- **Open**, queued as CPU-CYCLE-TIMING-REMAINDER (tier 2): HIGH SCORES' leaders and VS CHAMPIONS'
  header (measured, not modelled) and W2b's menus after its second race.
- **Time:** about 4 h 10 min from claim to merge. Review one round (2 should-fixes, 6 notes, all
  fixed). Gates: 96 steps same as main; 7 read as expected changes, all TRACK RECORDS frames 63 and
  86 after entry (text and `$00CE` only, pictures equal).
[R-0115](../docs/research/R-0115-cpu-cycle-timing.md) and [CPU-CYCLE-TIMING](./CPU-CYCLE-TIMING.md) hold the detail.

**10 November 2026: SOUND-PROCESSOR-TIMING is accepted (tier 1, #102) and integrated by merge commit.**
R-0114 asks whether the front end's waits on the sound processor can come from the native
driver's state instead of measured lengths (R-0109 item 5):
- **What the CPU waits on:** at a session's stop request (`$82:807E`, `$82:8097`) the running
  driver lowers its master volume by 8 on each timer-2 pulse (about 44,200 master clocks) before
  handing back (SPC `$0487-04B9`). Native's driver gets that reply within 102 clocks while its
  inputs are exact (8 of 8 sessions). After a race it is off: the reply wait by -94,980 to +72,880
  clocks, absolute -96,272 to +233,772, because the race's fade commands reach it at D-0010's
  anchors.
- **So the measured lengths stay:** over 190 sessions in 21 captures the driver is never better
  than them for any kind of session (short and held titles, podiums, races, the demo pad exit).
- **Native change:** two listed cases were not sound waits at all. The idle demo's title now
  starts with the menu's six-frame fade-out and a blank frame (`$80:93FB`, `$80:9885-98A3`), and
  the palette cycle restarts on the title's ninth frame, as the original's `$80:A1ED-A1EF` does.
  All 1,717 pictures over five title starts are now equal (main 1,687), and the cycle equals the
  original's on 1,440 frames.
- **Open**, queued as SOUND-PROCESSOR-TIMING-REMAINDER: the demo session's interrupts in the cued
  audio model, the waits after a race, and two untraced warm-boot differences.
- **Time:** about 6 h from claim to merge, just inside the 6-hour target. Review two rounds (one
  must-fix, 3 should-fixes, 2 notes; then approve). Gates: 100 steps same as main and three read
  as expected changes. One check failed only in the gates, on the report path's space.
[R-0114](../docs/research/R-0114-sound-processor-timing.md) and [SOUND-PROCESSOR-TIMING](./SOUND-PROCESSOR-TIMING.md) hold the detail.

**10 November 2026: OPEN-BRANCHES is accepted (tier 1, #101) and integrated by merge commit.**
R-0113 takes the 22 branches and sounds no capture of the original had run (R-0109 item 4) and
settles 14:
- **Captured and equal to the original (9 checks):** a race tie (VS DRAGSTER, both totals 3426),
  2P on track 44 with HUNTER's two-view effects, VS on track 42 in two views, NEXT TRACK's wrap
  after track 44, the 32nd demo race's wrap to track 0, the corkscrew ejection and the 9:5x warning
  (every sound command), and DEFINE PLAYER's erase of a league member on three routes.
- **Native change:** that erase now takes the rider out of every league they belong to, as
  `$83:9B60-9B82` and `$83:9C47-9D7F` do (standings row, pairing place, totals, best-time holder,
  pair cursor; `src/core/options_menu.cpp`). Before, the save image differed from the original's
  in 6, 14 and 55 bytes on the three routes; now in none outside R-0111's residual.
- **Argued unreachable (5):** lap fields of 10 and more, `$77:0749 = $FF`, HUNTER's `$83:D1D4`,
  the VS count's tie arm and the track menu's signed offsets.
- **Open (8)** and four pre-existing picture and timing differences (main's native gives the
  same pictures) are queued as OPEN-BRANCHES-REMAINDER.
- **Time:** about 4 h 40 min from claim to merge; review two rounds (3 should-fixes and 4 notes, then
  approve); gates 99 steps same as main and every task check passing, after reruns for two temp-path
  traps (the TMPDIR must be resolved and short).
[R-0113](../docs/research/R-0113-open-branches.md) and [OPEN-BRANCHES](./OPEN-BRANCHES.md) hold the detail.

**9 November 2026: CENSUS-REMAINDER is accepted (tier 3, #100) and integrated by merge commit.**
R-0112 reads the bytes R-0109 left unexplained, with access records for all 919 corpus runs (533 +
32 new, 2.80 M frames, all `status=passed`):
- **Headline:** 8,237 bytes (6.3% of the code banks) to **4,276 (3.3%)**: the 2,361 bytes of named
  open code (OPEN-BRANCHES), 1,875 bytes of small arms in 278 blocks, the printer's codes `$FA`,
  `$F5`, `$F4` (34) and the loop descriptor (6). With the new class "unreferenced" (3,415 bytes no
  operand, immediate, word or long pointer names) not accepted, 7,691 (5.9%).
- **Unreachable, newly argued:** the routine at `$81:CB24` (its only call jumped over by a `BRA`),
  the GAME PAK NOT FOUND screen behind the 8 KiB cartridge RAM check, four bank-crossing arms, a
  `BRK` and the IRQ handler; no unknown byte is left without a reading.
- **Data banks:** 86.7% read (R-0109 84.8%), every track stream now read; R-0093's open entries
  read, unused or outside every computed index under the records' value ranges, except bank `$A2`
  (rider poses of 4096 and more; the corpus's highest is 2,795).
- **Time:** about 3 h 20 min from claim to merge, 2 h 50 min of it access captures; records only,
  so no local gates.
[R-0112](../docs/research/R-0112-census-remainder.md) and [CENSUS-REMAINDER](CENSUS-REMAINDER.md) hold the detail.

**9 November 2026: SAVE-IMAGE-EXACT is accepted in part (tier 1, #99) and integrated by merge commit.**
Native's cartridge RAM image against the original's after every frame of R-0109's 919 routes
(5.05 M frames; the runner's new `--cartridge-trace`), from frame 406 (R-0111):
- **Write frames differing:** main 355,423, now 181,547 of 363,007; outside the bytes no later
  boot reads, 353,073 to 14,380, and 709 of 916 routes equal there (main 16).
- **Changed:** the empty save reads as power-on's `$FF` image; `$10AD`, `$074C-074F`, `$0750`,
  `$10A7`, the 2P/VS league totals at `$0618`, `$10B1`, `$1115-1117` written as the original does;
  a save during a race holds what the race writes; corrupt league cursors land where the
  original's 16-bit, mirrored store puts them. Pictures, rows, cues and timelines unchanged.
- **Left:** timing shifts (the boot's three-frame wipe), and queued as SAVE-IMAGE-REMAINDER the
  hunter-effects personal bests native's race adds to, the endings' `$10A7` stores and the rest of
  the value differences; OPPONENT-POSE-BOUNDS for a hardened-build abort at `presentation.cpp:243`.
- **Time:** about 8 h 25 min from claim to merge: two review rounds and two gate rounds (the gate
  recorder had to learn the new option).
[R-0111](../docs/research/R-0111-save-image-exact.md) and [SAVE-IMAGE-EXACT](SAVE-IMAGE-EXACT.md) hold the detail.

**8 November 2026: APP-PARITY is accepted (tier 1, #97) and integrated by merge commit.**
The shipped app (`unirally`) plays what `front_end_runner` plays, and can be compared with it
frame by frame (R-0110).
- **Defaults:** a player's launch has native audio and a save file (macOS
  `~/Library/Application Support/Unirally/unirally.sav`, XDG on Linux, `%APPDATA%` on Windows);
  `--no-audio` and `--no-save-file` opt out. `--hidden`, `--front-end-inputs` and
  `--fixed-controller-mask` keep the old silent, no-save runs, so no gate touches a player's save.
- **Idle demo:** its race reads the demo's own inputs on the runner's frames; a scripted pad
  press ends it where the runner does (main's app ignored it).
- **After a notice:** the script's own count carries on through a notice (`ScriptClock`); main's
  app picked the same notice again and never raced.
- **Per frame:** the app writes the runner's race rows and picture digests from shared writers
  (`src/core/lab_outputs`); the runner's outputs are byte-identical to main's.
- **Time:** about 7 h from claim to merge: the gates selected every step (2 h 46 min), and GitHub's
  release-download outage held the Linux CI job for about an hour (fixed by SDL-MIRROR, #98).
[R-0110](../docs/research/R-0110-app-parity.md) and [APP-PARITY](APP-PARITY.md) hold the detail.

**8 November 2026: SDL-MIRROR is accepted (tier 2, #98) and integrated by merge commit.**
GitHub's release downloads answered 504 on and off from about 08:40 UTC, failing the Linux CI job
at whichever app preset's SDL fetch hit one (APP-PARITY's run four times, a manual run on main
once). The lock (`tools/locks/frontend.json`) now lists libsdl.org's copy of the same archive as
`mirror_urls`; FetchContent tries it after GitHub's URL and `URL_HASH` still checks the archive.
[SDL-MIRROR](SDL-MIRROR.md) holds the detail.

**8 November 2026: COVERAGE-CENSUS is accepted (tier 3, #96) and integrated by merge commit.**
R-0109 measures how far native is from the whole original, now that R-0089's queue is done.
- **Corpus:** 651 new coverage captures (3.28 M frames): every replay manifest added since R-0089
  and the 537 track_reference captures R-0089 could not express (123 with preloaded cartridge
  RAM, written after frame 0; equal to the preloaded run on every recorded frame). They are the
  static map's eighth input: observed 88,343 to 94,637, inferred 11,231 to 5,311, unknown 24.0%
  to 23.7%.
- **Every byte:** of the 42,656 bytes that were unknown or inferred, 6,294 run, 11,255 are read
  as data, 12,610 are fill, 2,516 table, 707 cited by native and 1,037 shown unreachable.
- **Headline:** 8,237 bytes (6.3% of the code banks) are neither run, read, named nor shown
  unreachable; beside them stand the records' open limits (51 of R-0089's, 77 added since).
- **Routines:** 762, 581 run and cited, 165 run and not cited (11 write state native names
  nowhere), 16 never run (14 unreachable, 2 open).
- **Queue:** APP-PARITY (tier 2), SAVE-IMAGE-EXACT (1), CENSUS-REMAINDER (3), OPEN-BRANCHES (1),
  SOUND-PROCESSOR-TIMING (1), CPU-CYCLE-TIMING (1), PICTURE-RESIDUALS (2).
- **Time:** about 2 h 13 min of worker time; records only, so no local gates.
[R-0109](../docs/research/R-0109-coverage-census.md) and [COVERAGE-CENSUS](COVERAGE-CENSUS.md) hold the detail.

**7 November 2026: RACE-BRANCH-REMAINDER is accepted (tier 1, #95) and integrated by merge commit.**
R-0108 captures the race branches R-0107 found reachable but could not capture, on routes built on
purpose: a native search first, then only the finished routes on the original (cold boots, pad
inputs only).
- **Captured:** every form of the two-view arrow (both views, up and down, 0-3 chevrons, the
  erases and the blink's empty step) on 2P routes on tracks 11 and 34 where one rider trails;
  rider 1's stunt score of 100 or more (VS HILL CLIMB, to 152); the lift on leading support.
  Native already matched each on every picture and race row, so no C++ changed.
- **Unreachable:** a loop entry with a pose override (`$81:83A6`): only a loop step writes a loop
  pose, the pose is cleared before the step returns to 0, and the race's setup zeroes
  `$0200-$1796` before every race.
- **Open:** the loop descriptor facing away (`$81:83C4`, `$81:83EC`), not reached in 10,881 native
  loop entries; recorded as a limit, no task queued.
- **Static map:** a seventh coverage input (`race-branch-remainder/coverage/merged.json`); observed
  88,343 bytes, the unknown share still 24.0%. R-0089's queue is now done.
- **Time:** about 2 hours from claim to merge; records only, so no local gates.
[R-0108](../docs/research/R-0108-race-branch-remainder.md) and [RACE-BRANCH-REMAINDER](RACE-BRANCH-REMAINDER.md) hold the detail.

**7 November 2026: RACE-LISTING-BRANCHES is accepted (tier 1, #94) and integrated by merge commit.**
R-0107 is a census of the race code the static map knew only from the listing: the HUD's lap and
split arrows, rider 1's stunt score and the tile behaviours no capture had reached.
- **Reachable:** new captures of the original cover the one-view up and down arrows, the
  two-view arrow (idle demos and a league race), the lift, the unlocked push both ways, and loop
  entries with a refusal and its count back. Native already matched each on every row and
  picture, so no C++ changed.
- **Unreachable:** tile pair 4 (no map cell in the 45 tracks uses the tiles track 44's flag table
  gives it), pairs 30 and above (no flag table holds one) and pair 8's clamp (the count never
  exceeds 1 after the boot's RAM clear). Native keeps refusing them.
- **Not captured:** the two-view arrow's other forms, rider 1's score of 100 or more and three
  tile arms, queued as RACE-BRANCH-REMAINDER.
- **Static map:** a sixth coverage input (`race-listing-branches/coverage/merged.json`); about
  1,045 more observed bytes, the unknown share still 24.0%.
- **Time:** about 2 hours from claim to merge (D-0013's target 6 h); records only, so no local
  gates.
[R-0107](../docs/research/R-0107-race-listing-branches.md) and [RACE-LISTING-BRANCHES](RACE-LISTING-BRANCHES.md) hold the detail.

**7 November 2026: APP-LEAGUE-RACE is accepted (tier 1, #93) and integrated by merge commit.**
The app's scripted two-human races now read their inputs on `front_end_runner`'s frames, so its
league races equal the runner's (and so the original's):
- **Cause:** with native audio the app waits a race's loading frames, as the original does, but
  its script counter ran through them, so every scripted 2P, VS or league race read its pads late
  by the loading length (120-168 frames). `race_initialization_frame()` is now shared by the
  runner and the app, and the app's `ScriptedRaceFrames` numbers the reads as the runner does.
- **Results:** the app's cue log equals the runner's on podium-audio's warm route (main differs
  from 3180), `organic-full-tour-turnaround` through all five events, the podium and its way back
  (38,400 frames; on main the second race never ends), and 2P `twop-bowl` (main's race returns 48
  frames late). The runner is byte-identical to main's; the gates' 751 replayed invocations
  differ in none.
- **Gates:** `app-podium-audio` races that league in the app again (770 s); the runner's podium
  window equals PODIUM-AUDIO's `full-tour` capture of the original.
- **Time:** about 4 h 55 min from claim to merge (D-0013's target 6 h), 2 h 50 min of it gates.
[R-0106](../docs/research/R-0106-app-league-race.md) and [APP-LEAGUE-RACE](APP-LEAGUE-RACE.md) hold the detail.

**29 October 2026: CARTRIDGE-OPTION-BITS is accepted (tier 1, #92) and integrated by merge commit.**
R-0105 is a census of the cartridge's option words `$77:0742` and `$77:0750`: every bit, its
writers and readers, and whether the shipped game reaches it.
- **Fixed:** choosing a league pair or a VS race clears the title code's flag `$10D0`
  (`$83:958C`), and leaving the league slots clears the owed podium (`$0742` bit 13); the saved
  image carries bits 1, 2, 3, 8, 9 and 10 as the original writes them. Warm-boot captures
  380/380 and 260/260 pictures (main 281/380).
- **Unreachable or unused:** bit 4 is never set, bit 7 only cleared, bits 0, 6, 11, 14 and 15
  unused. `$12D1` and `scenery.14` are reached through NEON with one view and were already native.
- **Gates:** the app's podium check reached its podium only through the old bit-13 behaviour; it
  now stops before a league race where the app and the runner already differed. Queued as
  APP-LEAGUE-RACE.
- **Time:** about 5 h 20 min from claim to merge (D-0013's target 6 h).
[R-0105](../docs/research/R-0105-cartridge-option-words.md) and [CARTRIDGE-OPTION-BITS](CARTRIDGE-OPTION-BITS.md) hold the detail.

**28 October 2026: TWO-VIEW-POWER-BOUNCE is accepted (tier 1, #90) and integrated by merge commit.**
Under HUNTER's power bounce, both riders of a two-view race (2P, VS, the split demo, a two-view
league race) now land with landing matrix 0, as the original's `$81:94A8-94C3` gives it; in one
view only the player does.
- **Results:** race rows equal to the original past the old divergence on `twop-104`, `vs-124` and
  a new `twop-67` (5,973 of 5,973 each); the one-view `one-88` and the earlier HUNTER races
  unchanged. Full-length pictures 6,100, 6,099 and 6,089 of 6,100 (main 3,083-3,650), the rest
  R-0103's line-113 limit.
- **Time:** about 4 h from claim to merge (D-0013's target 6 h).
[R-0104](../docs/research/R-0104-two-view-power-bounce.md) and [TWO-VIEW-POWER-BOUNCE](TWO-VIEW-POWER-BOUNCE.md) hold the detail.

**28 October 2026: SPLIT-HUNTER-PICTURES is accepted (tier 2, #89) and integrated by merge commit.**
A two-view race in HUNTER mode ("faedine") now draws HUNTER's effects as the original does:
- **Effects:** "invisible unis" (no flip, riders blanked), wobble mode's mosaic in the lower view,
  the lower caption row's effect names, and hedgehog speed's skipped updates.
- **Results:** pictures equal on the split demo 2,245 of 2,254 (main 1,194); new 2P and VS
  captures 3,648 of 3,648 and 3,081 of 3,081; one-player races unchanged. The idle demo's caption
  rows are fixed too (991 of 1,006, main 963).
- **Limits:** 14 pictures differ on line 113 at mosaic size 6 (a BG1 map row, a hypothesis).
  Power bounce's landing in a two-view race is a race-state difference, queued as
  TWO-VIEW-POWER-BOUNCE (tier 1).
- **Time:** about 5 h 55 min from claim to merge (D-0013's target 6 h).
[R-0103](../docs/research/R-0103-split-hunter-pictures.md) and [SPLIT-HUNTER-PICTURES](SPLIT-HUNTER-PICTURES.md) hold the detail.

**27 October 2026: PODIUM-RETURN-TIMING is accepted (tier 1, #88) and integrated by merge commit.**
Native now runs late where the original's league menus run past the frame's end:
- **An event's pairs:** a cost model of the records, the pair's count and the standings' print
  (`menu_overruns.cpp`) places all 51 traced way outs in their measured frame. It counts the
  digit, leading-zero and sort loops, the NMIs the work crosses (the palette cycle's step costs
  about 1,100 clocks more) and the frame wait's sound-queue poll before its first read.
- **RECORDS with dense statistics:** `$83:97BD`'s percentages push RECORDS' entry a frame on when
  they run past the frame (`wr-stats2` 800 of 800 pictures, main 517).
- **Limits:** the podium's way back stays a frame early in 5 of 12 presses (it depends on the sound
  driver's poll phase). A three-member league's standings sit on a knife edge around units 15-23,
  moved by row order, ties, names and the palette step. Native's palette cycle drifts from the
  original's after a race returns frames apart.
- **Time:** about 10 h 45 min from claim to merge (D-0013's target 6 h). Six review rounds each
  found a real timing term. About 4 h went on full check reruns between rounds, which the gates
  repeat anyway; rounds now rerun only the model, tests and lints.
[R-0102](../docs/research/R-0102-menu-frame-overruns.md) and [PODIUM-RETURN-TIMING](PODIUM-RETURN-TIMING.md) hold the detail.

**27 October 2026: NAME-CHECK is accepted (tier 1, #87) and integrated by merge commit.**
The keyboard's OK runs the original's word check natively (`$83:84D9`):
- **Refusal:** a name holding one of the 71 listed words is refused with `$80:A4C9`'s line and the
  keyboard stays open. Pack v41 reads the list and the line from the ROM when the pack is built.
- **Lag:** a cost model of the check gives the frames OK's commit runs late (rider names of 8
  letters one, league names of 8-17 one or two); all 24 measured calls land in their measured frame.
- **Results:** pictures and sound schedules equal the original's for refused, accepted and long
  rider and league names (main: 119 of 1,206 pictures on `nc-refuse`). Gates pass against main.
- **Limits:** an accepted 15-letter league name with 118-134 matched characters may be a frame off;
  a league refusal's print across a frame boundary is not split; R-0097's one-frame text buffers
  remain. The gate catalogue does not hold this task's checks yet.
- **Time:** about 4 h 15 min from claim to merge (D-0013's target 6 h), half of it gates.
[R-0101](../docs/research/R-0101-name-check.md) and [NAME-CHECK](NAME-CHECK.md) hold the detail.

**26 October 2026: EVIDENCE-LARGE-FILES is accepted (tier 1, #86) and integrated by merge commit.**
The evidence captures over 480 MiB, which macOS will not compress transparently, are stored as
`NAME.zst`:
- **Converted:** 46 files, 38.64 GB, became 0.765 GB, each checked by SHA-256. Six were restored
  raw because their readers open them directly, so 40 stay converted.
- **Readers:** the three race-capture readers read through `tools/unirally_lab/capture_files.py`,
  and 90 local evidence scripts were patched to read either form.
- **Proof:** a full gate run (`--full`, every check) found all 105 checks against the original
  `same-as-main`. The review matched the LEAGUE-TOURS checks line for line against a run from
  before the conversion.
- **Disk:** 117 GB free, against 45 GB before TASK-EFFICIENCY.

**25 October 2026: TASK-EFFICIENCY is accepted (tier 2, #85) and integrated by merge commit.**
On the user's instruction to cut task time and disk use drastically,
[D-0013](../docs/decisions/D-0013-task-time-and-disk-budget.md) sets the rules:
- **Gates** run selectively (D-0012) and rerun only what a fix touches.
- **Order:** worker, then reviewer, then gates, so nobody waits on the heavy-run lock.
- **Liveness:** agents check a job's progress rather than only waiting for it.
- **Every heavy run** keeps the Mac awake and refuses to start below 15 GB free.
- **Every closeout** runs `tools/compact_evidence.py`, with a 1 GB budget for a task's new evidence.

Results:
- The compaction stored 586 identical files once and compressed 1,275, freeing 46.61 GB: free disk
  went from 45 GB to 88 GB, and every swap was checked byte for byte.
- The synthetic suite's timeout probe no longer fails spuriously under load.
- The about 40 GB of files over 480 MiB are queued as EVIDENCE-LARGE-FILES, after #84.

**24 October 2026: RECORD-SCREENS is accepted (tier 1, #83) and integrated by merge commit.**
OPTIONS' records screens now run as the original does, and PLAYER SCORES starts on the right rider
after any result:
- **TRACK RECORDS.** The logo slides up, the `$0C70` HDMA tables wipe the grid in and out over 57
  passes each, the grid is printed in two halves, and the scroll eases (`$80:E3E9`). Left and Right
  don't wrap and each latches separately; the stunt column shows scores. The way out returns to
  RECORDS' loop with no new print.
- **HIGH SCORES.** The leaders follow `$80:D7D5-D8F8`, including ties and the averages. That also
  writes `$77:10F9`/`10FB` as the original does. The screen exits through `$80:C206`: any button
  of either pad held on two frames running. Before, it left on pad 1's first press.
- **The rider word `$00CA`.** It is now written at the result screens' writers, the 1P scoring
  (`$83:879E`, before its frame wait) and NOW PLAYING's push and pull. Before, a 2P or VS result
  left the wrong rider for a later PLAYER SCORES.
- `$80:FBEE`'s menu after the podium was already native (LEAGUE-TOURS); a new capture confirms it.

Results: nine captures of the original equal on every picture: `rv-records` 2100/2100 (main 1141),
`rs-track` 2200/2200 (main 487), `rs-high` 2300/2300 (main 50), and the five `rs-ca-*` results.
`$00CA` is equal on every menu frame. The review's six withheld captures are equal too, except
`wr-stats2` (below). The sound schedules are equal with frame waits included (main differed on 20
and 31 frames). Every gate and sweep equals main, except the front-end sweep's 11 TRACK RECORDS and
HIGH SCORES manifests.

Recorded limits: with dense statistics, RECORDS' entry (`$83:97BD`) runs past its frame, so the
original's menus are a frame behind native's from there (on main too; added to
PODIUM-RETURN-TIMING). Prints that run past their frame leave one or two text-buffer frames
differing, with no picture affected. Assets 29/30 are not in pack v40.
[R-0100](../docs/research/R-0100-record-screens.md) and [RECORD-SCREENS](RECORD-SCREENS.md) define
the domain.

**17 October 2026: PODIUM-AUDIO is accepted (tier 1, #82) and integrated by merge commit.**
The league's podium now plays its music natively; before, it was silent.
- **The session.** On the podium entry's frame 19 the original loads the medal award's sound set
  (`$82:E06F`), polls the driver and sets effect gain 255. The pack already has the set (v40).
- **The music.** The podium loop counts its passes in `$1365`; each of the first three sends
  effect gain 255, music gain 127 and the music start with eight polls (`$82:DEBC-DEFE`), each
  pass at its own clock (D-0010).
- **The way out.** The review found two more differences in the same loop, both fixed: a press on
  the first pass leaves before the music, and the exit test is the original's (A, X, L, R, B, Y,
  Select, Start or Left/Right held on either pad, never Up or Down); native had tested pad 1 only
  and counted Up and Down.

Results: all 8 podiums in six captured schedules and the review's five press captures equal the
original's cue schedule, frame waits included; the driver check equals on all 2,712,437 writes
and 10,763,786 stereo pairs; 6 of 8 podiums are 88-99% of PCM windows within 1 dB; the app's
producer plays through a podium with no drop after the boot's. Every gate and sweep equals main.

Recorded limits: the music start reaches the driver a pass apart from the original in 2 of 8
podiums (the driver's phase after the upload); the podium's way back a frame late stays with
PODIUM-RETURN-TIMING. LEAGUE-TOURS' cue derivation hid the first pass's words (34 lines per podium,
not 7). [R-0099](../docs/research/R-0099-podium-audio.md) and [PODIUM-AUDIO](PODIUM-AUDIO.md)
define the domain.

**16 October 2026: LEAGUE-TOURS is accepted (tier 1, #81) and integrated by merge commit.**
A league now plays natively through every tour, not only CRAWLER's:
- **Tours.** After a podium, PICK TOUR's cursor starts on the next tour, Y returns to PICK TOUR,
  and the league's back paths slide as the original's.
- **Races.** HUNTER's reversal applies to the second human's pad. NEON runs with two views. A
  stunt event reads port 2 as the second pad. Odd leagues' computer opponent is chosen as the
  original does, ANTI-UNI on HUNTER.
- **Scoring.** The least-wipeout bonus compares the words the original compares; R-0073's code
  counted wipeouts and misscored five-member leagues. Event totals, played counts and stunt
  totals are written on the original's frames. A computer opponent's voices overrun their class
  table into saved best times, as the original's do (pack v40).
- **Awards and podium.** POINT AWARDS slide and print in two passes, and the podium's fade and
  title set are on the original's frames.

Results: every league race in five driven captures (a 3-, 4- and 5-member league among them)
equals the original on every update. The league's cartridge RAM fields are equal but for
one-frame pair timing. The first tour's frozen gate is unchanged, and every gate and sweep equals
main or improves.

Recorded limits: in some podiums the original returns a frame later; an event's pairs start a
frame apart; on HUNTER's track 41 an HDMA scroll write corrupts the original's mode-7 multiply.
These leave later menus' pictures 44-77% equal, and one computer race in a five-member league
different. Queued: PODIUM-RETURN-TIMING and PODIUM-AUDIO. [R-0098](../docs/research/R-0098-league-tours.md)
and [LEAGUE-TOURS](LEAGUE-TOURS.md) define the domain.

**14 October 2026: MENU-INPUT is accepted (tier 1, #79) and integrated by merge commit.**
The menus now take input as the original reads it where native differed:
- **The keyboard.** Start goes straight to OK, Left and Right repeat while held (19 frames, then
  every 7), inputs are tested in the original's order, and a league's name takes 17 characters.
- **The league member picker.** A or Start finishes; B, Y or X mark; the choice is latched.
- **PLAYER SCORES and GROUP TABLES** run frame by frame: Up first, Select as Down, GROUP TABLES'
  Up and Down change the league, LOST as 100 less WON% and FAILED%, the original's sort and bars.
- **OPTIONS.** Every way back turns the hidden markers, the two warnings leave on any other
  button, and the rider words `$00CA` and `$017D` are written where the original writes them.
- VS refusing the champion, the continuation's wrap, the second pick and the awards' press were
  already native; new captures confirm them.

Results: 22 captures of the original (12 the task's, 10 the review's) equal on every picture
but four: `league-name` and `rv-kb` (the long-name lag), `rv-records` (HIGH SCORES) and
`awards-press` (the awards' slide, as main). Sound schedules equal but the long-name lag's 5
frames and the awards' 1, as main. Every gate and sweep equals main. Queued: RECORD-SCREENS and
NAME-CHECK. [R-0097](../docs/research/R-0097-menu-input.md) and [MENU-INPUT](MENU-INPUT.md) define the domain.

**12 October 2026: DEMO-AUDIO is accepted (tier 1, #77) and integrated by merge commit.**
The idle demos now have native sound, and the app's audio producer runs through them and back to
the menus. The demo turns out to have its own sound set (driver 50, the award's tables, score 56,
the slots at `$83:FC35`). Score 56 is R-0093's unpacked block at `$93:F712`, and pack v39 adds it
with samples 02, 23 and 34. The native driver gained the note-space slide controls 93-95.
- **Sound cues:** equal to the original's on `demo-pad-early`. The other four schedules differ on
  2-6 frames, all one held-title slide a frame early (D-0010's upload timing). `demo-long` is 6 of
  103,162 lines.
- **Driver check:** every write and raw stereo pair equal on `demo-cold-full` (6,406,928 pairs).
- **Anchored PCM:** 88.2% of `demo-cold`'s windows within 1 dB.
- **Gates:** every gate and sweep equals main.
[R-0096](../docs/research/R-0096-demo-audio.md) and [DEMO-AUDIO](DEMO-AUDIO.md) define the domain.

**11 October 2026: ACCESS-REGISTER-ORDER is accepted (tier 2, #75) and integrated by merge commit.**
The access derivation now applies the frame's register stores to its DMA parameter shadow in
instruction order. Before, a store resolved through a pointer reached the shadow after every
direct store of the frame, so a DMA enable stored that way logged the frame's last channel
parameters. Two synthetic tests fail before the fix; the independent review approved. R-0089's corpus re-measured (236 runs): no
record has a resolved register store, every reduced run and R-0093's totals are byte-identical,
so R-0093 stands. [ACCESS-REGISTER-ORDER](ACCESS-REGISTER-ORDER.md) has the details.

**11 October 2026: ACCESS-ROUND-READS is accepted (tier 2, #74) and integrated by merge commit.**
The access derivation now records only the resolution round it keeps. Before, a round discarded for
a conflict, or a resolution dropped after the last round, left its ROM reads (and stored values,
register stores and DMA log entries) in the record. A round is now kept once it reproduces the
writes it was resolved against, so a frame that settles in two or three rounds keeps its accesses
instead of dropping them; records count frames by rounds (`resolution_rounds`).

Results: R-0089's corpus re-measured (236 runs, 1,666,993 frames): no frame needed more than one
round, every reduced run and R-0093's totals are byte-identical, so R-0093 stands. Nine synthetic
tests cover the multi-round paths. Offered as a separate task: resolved register stores reach the
DMA log's register shadow after the frame's direct stores.
[ACCESS-ROUND-READS](ACCESS-ROUND-READS.md) has the details.

**11 October 2026: EVIDENCE-RETENTION frees 88 GiB of disk (131 GB of files) under [D-0011](../docs/decisions/D-0011-evidence-retention.md).**
On the user's instruction, captures that no current gate, in-flight task, recently merged task
or tool reference reads are deleted, and their recipes are kept: manifests, capture scripts,
settings, digests, and every file under 1 MiB. 2,594 files in 75 folders went. The 26
gate-read folders, the protected folders and 32 folders without a recognisable recipe stay. A
capture a record cites can be regenerated from its recipe and checked against its digests.
[GATES-AGAINST-MAIN](GATES-AGAINST-MAIN.md) is queued (tier 1) to compare changes against accepted native code
rather than stored captures of the original. See [EVIDENCE-RETENTION](EVIDENCE-RETENTION.md).

**11 October 2026: TWO-HUMAN-STUNTS is accepted (tier 1, #72) and integrated by merge commit.**
The four stunt events (BOWL, JUMPS, HILL CLIMB, DOWNER and their tour repeats) are playable with two
humans in 2P and VS: both riders' tallies and scores, the split HUD, the result with rider 1's
columns, VS mode 2's counters and VS CHAMPIONS, REMATCH on a tie, and the challenger. The menus
around them read pads through the original's `$0742` gate (pad 2 on NOW PLAYING, PICK TOUR and
PICK TRACK, the challenger's gate held through the continuation), Y returns to the continuation,
NEXT TRACK wraps and skips unopened tours, and VS CHAMPIONS' row frame follows the number of
records placed. It also repairs the one-player stunt result that LEAGUE had broken.

Results: race rows equal on every two-human capture (the review's W1-W4b too); W1-W4b's pictures
equal but 4 race frames of 4 px and one rename-keyboard frame; 11 two-human restore checks continue
to the race's end; the race sweep 0 differences; sound schedules equal. Recorded limits (R-0095):
DOWNER's mode-7 latch race, a one-scanline league table overrun, the `$0618` league-total write
from a 2P/VS result, `$77:10B1`'s 57-frame window. [R-0095](../docs/research/R-0095-two-human-stunts.md)
defines the domain. Pack profile v38.

**10 October 2026: CREDITS-NAME is accepted (tier 1, #70) and integrated by merge commit.**
The two rider-name cheats are native. Rename rider 0 "credits" and the next race shows the
original's 500-frame credits picture and ends as a restart; rename it "faedine" and the next
three races, on any track, run with HUNTER's tag effects and opponent tier. Both rename the
rider "mike". Making them reachable in split races exposed R-0052's two open variants (the
opponent's announcement queue and the screen flip's "invisible unis"), now native too.

Results: the credits picture equal on all 800 pictures and 3,676 sound cues; "faedine" races
equal on every race row (one-view and the review's split demo, 2,201 rows); every frozen gate and
sweep equals main. The split picture's HUNTER effects are queued as SPLIT-HUNTER-PICTURES.
[R-0094](../docs/research/R-0094-name-cheats.md) defines the domain. Pack profile v37.
**10 October 2026: DATA-COVERAGE is accepted (tier 2, #71) and integrated by merge commit.**
It measures which ROM data the original reads over R-0089's 236-run corpus: 1,562,774 of
2,097,152 bytes, with 0 unresolved accesses after the new `access capture --resolve-rmw`. Findings:
- **The flagged entries are the tracks.** R-0089's 45 flagged directory entries are the 45 track
  streams. The never-run `$81:BB7A` sits on a branch no call site reaches.
- **A second directory.** `$82:B7DD` holds the track scenery directory, 41 entries.
- **Read but not extracted.** The demo's sound set (samples 02, 23, 34) and the rest of the
  sound uploads, around the driver D-0009 reimplements.
- **Unread and unpacked.** The credits-cheat picture, now in CREDITS-NAME's PR, and bank `$A2`.
- **Static map.** Regenerated with a merged corpus map, its unknown share falls from 40.4% to
  24.0%. Since this task, `coverage static-map` and `disassemble` need a fifth raw capture:
  `local/evidence/data-coverage/corpus-coverage.json`.
[R-0093](../docs/research/R-0093-data-coverage.md) and [DATA-COVERAGE](DATA-COVERAGE.md) have the details. It ran beside the
WIPE-RAM/CREDITS-NAME lane, sharing heavy runs through `local/locks/heavy-run.sh`.

**10 October 2026: WIPE-RAM is accepted (tier 1, #69) and integrated by merge commit.**
The main menu's hidden code, Left+A+L+R, now opens the original's WIPE RAM menu instead of a
notice: WIPE RAM shows the warning, Select+Y+A resets the cartridge RAM to its factory state and
any other button cancels; MAIN MENU returns. The reset shares the boot's own wipe, and the app's
save file holds the result. Pack profile v36 adds the menu's and messages' text.

Results: eight captures of the original equal on every compared frame (12,349 frames) and every
sound cue; from three saved images the image after the reset equals the original's byte for
byte; the review's seven withheld captures equal too. Every frozen gate and sweep equals main.
[R-0092](../docs/research/R-0092-wipe-ram.md) defines the domain. Next in this session's lane:
CREDITS-NAME; DATA-COVERAGE runs in a parallel session.

**10 October 2026: MODE-AUDIO is accepted (tier 1, #68) and integrated by merge commit.**
With `--native-title-menu-audio` the app now plays native audio through 2P, VS, LEAGUE and
OPTIONS, not only the one-player game.
- **The menus' sounds.** Native was silent in those menus; every move, choice, slide, keyboard
  key, league member and award sound and refusal now plays at the original's call, and TRACK
  RECORDS and PLAYER SCORES too. A split race's finish fade has its own call site.
- **The app** keeps its audio producer running past any main menu choice but the idle demo.

Results:
- Captured from the original: OPTIONS' schedules and five of the review's are equal line for
  line; 2P, VS and league differ on 2-4 frames each, all at slides whose pictures already differ
  there. R-0077's one-player schedules stay equal.
- Through the audio runner: OPTIONS rename 99.6% and a 2P race 95.7% of 20 ms windows within
  1 dB of the original.
- Every frozen gate and sweep equals main.

[R-0091](../docs/research/R-0091-mode-audio.md) defines the domain. Queued: DEMO-AUDIO (the idle demos
are still silent) and MENU-INPUT (menu input read from the listing and not native). Next:
WIPE-RAM (R-0089's queue item 3).

**10 October 2026: SAVE-FILES is accepted (tier 1, #67) and integrated by merge commit.**
The app keeps the game's cartridge RAM between runs: `unirally --save-file PATH` (or `frontend run
--save-file PATH`). Records, player names, leagues, medals and open tours survive a restart.
- **The file** is the original's 8 KiB image, so an emulator's save of the ROM loads too. Native
  reads its fields at power-on, as the original does; at the boot's check an image with the
  signature `$83:8000` keeps them and the boot skips the wipe, anything else is wiped.
- **Cold starts** are unchanged, and native's cold image now equals the original's byte for byte.

Results:
- Perturbing saved images showed which bytes a later boot reads; over the 236 corpus runs every
  record field is equal at every compared frame in 130, the rest being write timing, one overlap
  and other modes' gaps (league, two-human restart, VS mode 2), queued to their tasks.
- Warm boots from the original's saves show the same screens; pictures differ only around the
  sound program's handshakes (14,809 of 18,750 every-5th pictures equal), a known class.
- Every frozen gate, the race and front-end sweeps and all capture comparisons equal main.

[R-0090](../docs/research/R-0090-save-files.md) defines the domain and the limits (a few transient bytes
keep the boot's values in a native save). Next: MODE-AUDIO (R-0089's queue item 2).

**9 October 2026: COVERAGE-GAPS is accepted (tier 3, #66) and integrated by merge commit.**
The coverage roadmap's queue was done, so this task measured what is left. Every captured
scenario behind the accepted tasks (236 captures, 1.67 million frames) was run again with
instruction coverage.
- They execute 85.7% of the known code in banks `$80-$83` and 600 of its 636 routines. The rest
  is mostly unrolled loop tails, HUNTER's effects (captured another way) and listing-only
  branches, plus four features: an unused-looking compressed graphics format, the "credits"
  name cheat, the WIPE RAM menu and HUD fields for values never shown.
- The records' own limits add the larger missing features: the app keeps no saves between runs,
  2P, VS, league, OPTIONS and the idle demos are silent, two-human stunt events are refused, and
  league covers its first tour only.

[R-0089](../docs/research/R-0089-coverage-gaps.md) has the inventory and a nine-task queue. Next ready:
[SAVE-FILES](SAVE-FILES.md).

**9 October 2026: DEMO-PICTURES is accepted (tier 1, #65) and integrated by merge commit.**
The idle demos' pictures now match the original far more closely: 963 of 1,006 retained pictures
of a cold lap are equal, up from 906.
- **GO.** The countdown's GO is chosen on the race's own contact phase `$0300`, not the updates
  since the race began. That was wrong in a demo race, and in HUNTER races, where a skipped update
  leaves the phase alone (track 41's winner banner now matches on 104 of 104 pictures).
- **The menu after a demo.** The palette hook runs twice on its first frame after a timer return
  (an NMI is pending), except after the first demo and in cycles with a short title. All 16,432
  idle-menu frames' palette words equal the original's.
- **The title's wave.** Every title after the first holds one blank frame before the wave starts.

Results:
- The lap's race words stay exact on 34 of 34 cycles; a withheld 49-cycle lap confirms the palette
  rule on all 24,470 idle-menu frames.
- The eleven frozen gates, the race sweep, every split, pause and menu picture, the cue schedules
  and the original's track sweeps equal main; the three attract-demo manifests change as expected.

Not covered: two title starts (cycles 10 and 17) where the sound processor keeps the menu six
frames longer, and 41 small race sprite pictures also on main.
[R-0088](../docs/research/R-0088-demo-pictures.md) defines the domain. Next: COVERAGE-GAPS, a fresh inventory
of what native still does not cover.

**9 October 2026: IDLE-DEMO-ROTATION is accepted (tier 1, #64) and integrated by merge commit.**
The main menu's idle demos now play the original's whole rotation instead of stopping after two.
- **Rotation.** The demos take the race tracks below 40 in turn, skipping the stunt events
  (`$77:10C8`), alternate split and one-view races (`$77:1115`), and pair the riders from the track,
  the race counter and the menu's palette phase. Each race starts the track's sound-load offset
  plus 7 frames after the choice. New state formats save every demo race.
- **Fixes on the way.** The second demo had regressed since 7c301dd (its computer opponent took the
  human tier; 1,651 of 1,901 rows differed from R-0070's reference): repaired. MIKE gets no hints as
  rider 1, and a rider whose marker switches the AI off is left neutral.

Results:
- A cold lap (34 cycles, 102,000 frames) equals the original on every race frame with the
  capture's short titles replayed; the rotation and race starts hold over two laps (66 cycles).
- The eleven frozen gates, the race sweep and 174 of 179 front-end manifests equal main; the other
  five are the repaired second demo and idle runs that now continue.

The menus' sound handshake shortens some titles by a frame unpredictably; native keeps the common
length. 906 of 1,006 retained pictures are equal; the classes are queued as
[DEMO-PICTURES](DEMO-PICTURES.md). [R-0087](../docs/research/R-0087-idle-demo-rotation.md) defines
the domain. Next ready: DEMO-PICTURES.

**9 October 2026: PORTABLE-CORE-IDENTITY is accepted (tier 2, #63) and integrated by merge commit.**
The laboratory accepts the reference core by its source, not by one binary hash, so Linux (and a
rebuilt Mac core) can build the pack from a ROM and run the reference tools.
- **Why.** 16 tools compared the core library's SHA-256 with the Mac's `e59bf88d`. The hash also
  depends on the compiler, SDK and build path: Linux builds differ, and so does a rebuild of the
  same source on this Mac today.
- **Now.** `core_identity` accepts a library `reference build` made from the lock's commit and
  patch, or one in `tools/locks/verified-cores.json`; `core_check` compares a library's run of a
  stored capture with it frame by frame. D-0001 records the reading.

Results:
- Ubuntu 24.04 aarch64 and x86_64 (Docker) build the v35 pack from the ROM byte-identical to the
  Mac's (`a12a41ec`), and the app runs on it.
- The Linux libraries reproduce stored Mac captures on every frame, and on aarch64 the eleven
  frozen gates pass with the Mac's row digests. On the Mac nothing moved.

[PORTABLE-CORE-IDENTITY](PORTABLE-CORE-IDENTITY.md) lists the limits (frozen gates read
the stored Mac captures; save states stay library-specific). ATTRACT-DEMO, listed as ready since
29 September, was in fact accepted then (#44); its record is corrected. Next, at the user's
request: the idle demo cycles after the second (R-0070's open "later cycles"). No M4 tag, reset,
spending or provider change is authorized.

**9 October 2026: ROLLING-CONTACT is accepted (tier 1, #62) and integrated by merge commit.**
A rider rising into the underside of a high tile now leaves it as in the original.
- **Cause.** The contact routine stops the rider's horizontal motion at an inverted face
  (`$81:924E-9275`), then sets velocity y from the slope using the stopped velocity x
  (`$81:96B6`, `$0FA9`). Native used the velocity x from before the stop.
- **Fix.** `follow_slope` reads the velocity x that the inverted-face test left.

Results:
- HUNTER-EFFECTS' `w-rev-buttons` goes from 1,737 to 2,210 of 2,210 exact updates.
- Six more original captures on tracks 14, 21, 23, 40 and 41 (two of them the review's withheld)
  are exact to the end; main diverges on each where the fix changes velocity y.
- The eleven frozen gates, the race sweep (432 runs, 0 differences), the front-end sweep (179 of
  179) equal main, and HUNTER-EFFECTS' 62 track captures stay exact.

[R-0086](../docs/research/R-0086-rolling-contact.md) and [ROLLING-CONTACT](ROLLING-CONTACT.md)
define the domain; no capture shows the opponent on this branch. No standing rule to chain tasks:
this session stops here. Ready tasks: PORTABLE-CORE-IDENTITY, ATTRACT-DEMO (OpenAI). No M4 tag,
reset, spending or provider change is authorized.

**6 October 2026: AUDIO-UPLOAD-SPEED is accepted (tier 1, #61) and integrated by merge commit.**
Sound-set uploads (race, title, award, ending) are now well above real time: at least 16x in
optimized builds and 6.5x in debug, from 1.2x and 0.8x.
- **Why it was slow.** The native sound processor yielded to the CPU by throwing an exception at
  every port access, and unwinding took most of the time.
- **Fix.** The IPL and driver ask before each port access whether the CPU takes control and stop
  with a return.
- **Results.** Every native audio event and PCM pair equals main's on all 65 cued schedules, and
  the checks against the original are unchanged. Debug builds now keep up: a scripted HILL CLIMB
  run in `app-debug` drops only the boot's silence, and the app reports each drop's peak level.

**No standing rule to chain tasks** (D-0004, 6 October 2026). The "until weekly usage reaches 80%"
instruction was for one weekend. A session finishes the task in hand and stops; it claims another
only when the user asks. Ready tasks: ROLLING-CONTACT, PORTABLE-CORE-IDENTITY, ATTRACT-DEMO. No M4
tag, reset, spending or provider change is authorized.

**6 October 2026: TWO-HUMAN-RESTART is accepted (tier 1, #60) and integrated by merge commit.**
What happens after QUIT restarts a two-human race in its countdown:
- **The restart.** The original goes back to the same mode's own NOW PLAYING, with mode,
  pairing and VS flags unchanged. Native already did this. R-0079 had named the one-player
  handler; R-0084 corrects it.
- **NOW PLAYING's counts.** They print in 2P only, from the session's wins, and 2P's second rider
  choice resets them. VS never shows them, restarted or not.
- **Finish poses.** The cartridge race counter `$77:10B1` counts every race, aborted ones too, and
  picks the pose tables. Native now carries it as race state, so any race after a session's
  second, one-player included, takes tables 3-6. Two-view saves and league wrappers gain a byte.

Results:
- VS, 2P and league restarts and a VS control match the original's race words on every race frame.
  The restarted races' finishes now match too.
- The front-end sweep's pictures against the originals: 6 better, none worse.
- The eleven frozen gates and the race sweep equal main.

The remaining picture gaps also show on main. They and four listed limits are in
[R-0084](../docs/research/R-0084-two-human-restart.md), which with
[TWO-HUMAN-RESTART](TWO-HUMAN-RESTART.md) defines the domain. Next ready: AUDIO-UPLOAD-SPEED,
ROLLING-CONTACT, PORTABLE-CORE-IDENTITY, ATTRACT-DEMO. No M4 tag, reset, spending or provider
change is authorized.

**6 October 2026: SPLIT-RIDERS-UNDER-INK is accepted (tier 1, #58) and integrated by merge commit.**
The riders' look animation (their seat and head) is now race state.
- **Why.** In the original, the end of a rider's scripted glance clears that rider's idle latch
  (`$82:87AD`). R-0036 showed that can't happen in one-player play, but an idle human rider 1
  reaches it. Native kept the look in picture history only, so the latch never cleared and an
  idle rider 1's pose drifted from the original's.
- **Look.** The race update now runs the look at `$83:CDA6` and clears the latch.
- **Saves.** Two-view saves and league wrappers carry the look (46 bytes); one-player race layouts
  are unchanged.
- **Ink over BG1.** The split HUD's ink now shows a rider behind a BG1 priority tile, as the
  original's colour math does.

Results:
- All 21 split captures, including the review's withheld `idle2`, equal the original on every
  race frame: race words, both idle latches and both riders' look.
- `vs-idle` goes from 350 to 796 equal pictures (every race-time picture), `idle2` from 2,320 to
  5,974 of 5,974, and `leaguefin`, `mike1` and `p2pause` are now exact.
- The eleven frozen gates and the race sweep equal main.

One `zzap` picture (22 pixels at the split line) remains open in
[R-0083](../docs/research/R-0083-split-riders-under-ink.md), which with
[SPLIT-RIDERS-UNDER-INK](SPLIT-RIDERS-UNDER-INK.md) defines the domain. Next ready:
TWO-HUMAN-RESTART, AUDIO-UPLOAD-SPEED, ROLLING-CONTACT, PORTABLE-CORE-IDENTITY, ATTRACT-DEMO. No
M4 tag, reset, spending or provider change is authorized.

**6 October 2026: SPLIT-CAPTIONS is accepted (tier 1, #57) and integrated by merge commit.**
A two-human split race's HUD text now matches the original's throughout the race:
- **Rider 1's tutorial hints.** Rider 1 has its own hints, from its own tutorial bit (never for
  MIKE, an oddity of the original), in its own queue every 300 updates. Its first scoring event
  ends them, and its bit is written back in 2P, VS and league pairs.
- **The split field chain.** The split HUD writes one field a frame in the original's order, so
  captions and the lower clock land on the original's frames.
- **CONTINUE.** It clears the pauser's view.
- **The ink over the riders.** In races from the menus, the HUD ink takes the riders' colour math.
- **Smaller fixes.** Rider 1's splits keep their sign, and a pause message's quote draws nothing.

Results:
- Rider 1's queue equals the original's on every race frame of all 18 split captures.
- No picture is worse than main.
  - `twop-plain` goes from 238 to 530 of 530 equal pictures, `league` from 410 to 710 of 710,
    and `zzap` from 5,093 to 6,064 of 6,074.
  - The review's withheld `mike1` and `p2pause` have 2,695 of 2,700 and 2,892 of 2,900 equal.
- The eleven frozen gates and the race sweep equal main (432 runs, 0 differences).
- The 51 differing front-end manifests are all two-human races or league runs. Race state
  differs in rider 1's hints and what they hold up; a league race against the computer differs
  only in the wrapper's last byte, now "hints over".

The remaining race-time differences are the riders under the ink, queued as
[SPLIT-RIDERS-UNDER-INK](SPLIT-RIDERS-UNDER-INK.md).
[R-0082](../docs/research/R-0082-split-captions.md) and [SPLIT-CAPTIONS](SPLIT-CAPTIONS.md)
define the domain. Next ready: SPLIT-RIDERS-UNDER-INK, TWO-HUMAN-RESTART, AUDIO-UPLOAD-SPEED,
ROLLING-CONTACT, PORTABLE-CORE-IDENTITY, ATTRACT-DEMO. No M4 tag, reset, spending or provider
change is authorized.

**5 October 2026: SPLIT-RACE-END is accepted (tier 1, #56) and integrated by merge commit.**
A two-human race now ends as the original's does: the finish display counts only once both riders
have finished (`$83:E7C3`), so 2P and league pairs race on until the second rider finishes, and VS
finishes the second rider with no time when the first finisher's banner ends, 360 updates after
its first odd update (`$83:EA5D`/`$83:EBCB`). VS keeps both banner drivers in race state, and its
split saves grow by 8 bytes; every other layout is byte-identical. The forced rider's view dims
and its clock freezes. Four captures equal the original's race words to the result:
- `vs-idle`, VS with pad 2 idle;
- the review's `vs-opp`, rider 1 first;
- `zzap-long`, 2P to 8,308 frames;
- `league-idle`, a league pair that waits.

The result loads on the original's frame, and restores across the force are byte-identical. The
eleven frozen gates, the race sweep (432 runs, 0 differences) and 169 of 179 front-end manifests
equal main. The other ten are TWO-PLAYER-VS's: the VS block in the state, and mode-1's 2P race
now running on as the original's does. [R-0081](../docs/research/R-0081-split-race-end.md) and
[SPLIT-RACE-END](SPLIT-RACE-END.md) define the domain. Next ready: SPLIT-CAPTIONS,
TWO-HUMAN-RESTART, AUDIO-UPLOAD-SPEED, ROLLING-CONTACT, PORTABLE-CORE-IDENTITY, ATTRACT-DEMO. No
M4 tag, reset, spending or provider change is authorized.

**5 October 2026: SPLIT-HUD-GAPS is accepted (tier 2, #55) and integrated by merge commit.**
A split race's HUD now follows the original's split routine: each rider's caption in its own view,
the trailing rider's arrow in its own view at the split rows and full length, each view's colour
math under its ink (TONY's subtracts), a finished view dimmed in every split race, and the lower
clock blank once rider 1 finishes. Over R-0079's eleven captures the paused pictures go from 731
equal to 970, with none differing outside caption cells; a race without a pause loses every class
but captions; the reviewer's 2P ZOOM ZOO run has 4,940 of 6,074 pictures equal (main 1,272), every
side arrow exact. Race state, the eleven frozen gates, the race sweep, the split demo's pictures
and all one-player screens are unchanged. [R-0080](../docs/research/R-0080-split-hud.md) and
[SPLIT-HUD-GAPS](SPLIT-HUD-GAPS.md) define the domain. Queued:
[SPLIT-CAPTIONS](SPLIT-CAPTIONS.md) (tier 1: rider 1's tutorial hints, the split upload
order, the HUD's layering and lower sign) and [SPLIT-RACE-END](SPLIT-RACE-END.md) (tier 1:
native ends a two-human race when the first rider's finish display ends). Next ready:
SPLIT-CAPTIONS, SPLIT-RACE-END, TWO-HUMAN-RESTART, AUDIO-UPLOAD-SPEED, ROLLING-CONTACT,
PORTABLE-CORE-IDENTITY, ATTRACT-DEMO. No M4 tag, reset, spending or provider change is authorized.

**5 October 2026: SPLIT-PAUSE-MENU is accepted (tier 1, #54) and integrated by merge commit.**
Either player now pauses a two-pad race (2P, VS, a league pair) as in the original: pad 2's Start
opens the menu in pad 2's view, the release waits for both Starts, a quit or restart goes to the
confirming pad's total, and either human's restart returns to NOW PLAYING. Every league race,
against the computer too, shows the pauser's rider's message after the countdown (pack v35 adds the
table). The authored pause panel is gone; split races dim to brightness 7 like one-player ones.
The pause words, countdown, camera, laps and finish flags equal the original's on 11,348 race
frames of eleven captures (four of them the reviewer's); 731 paused pictures are equal and the
others differ only where existing split-race gaps show, queued as
[SPLIT-HUD-GAPS](SPLIT-HUD-GAPS.md). The eleven frozen race gates, the race sweep and 169
of 179 front-end manifests equal main (the other ten differ only in paused pictures and, in one,
the new lower-view byte). [R-0079](../docs/research/R-0079-two-pad-pause.md) and
[SPLIT-PAUSE-MENU](SPLIT-PAUSE-MENU.md) define the domain;
[TWO-HUMAN-RESTART](TWO-HUMAN-RESTART.md) holds the menus after a two-human restart. Next
ready: SPLIT-HUD-GAPS, TWO-HUMAN-RESTART, AUDIO-UPLOAD-SPEED, ROLLING-CONTACT,
PORTABLE-CORE-IDENTITY, ATTRACT-DEMO. No M4 tag, reset, spending or provider change is authorized.

**5 October 2026: CLASSIC-PAUSE-MENU is accepted (tier 2, #53) and integrated by merge commit.**
Pausing a one-player race now shows the original's pause picture: the whole screen at brightness 7
and CONTINUE GAME / QUIT with a "<" in the race's text layer (`$83:F63E-F979`), the HUD hidden
under the words, a countdown digit's window over them, and CONTINUE GAME clearing the player's
split cells until the HUD queue writes them again. In the live check the user could not find how
to quit; QUIT now says what the second choice does from the menus (R-0060). The standalone
`--track` race restarts from the same menu and labels it RESTART. Native pictures equal the
original's on 1,931 of 1,931 frames of six captures (586 with the menu open) and on the
reviewer's two withheld captures (200/200, and 2,259/2,260 where the one difference is an
existing arrow gap main draws too). Race state is unchanged: the eleven frozen gates, 2,387,105
updates of the race sweep and 179 front-end manifests equal main; the sweep's only differing
pictures are 400 with the menu open. [R-0078](../docs/research/R-0078-pause-menu-picture.md) and
[CLASSIC-PAUSE-MENU](CLASSIC-PAUSE-MENU.md) define the domain; split-screen pauses (pad 2,
the pause messages) are the new tier-1 [SPLIT-PAUSE-MENU](SPLIT-PAUSE-MENU.md). Next
ready: SPLIT-PAUSE-MENU, AUDIO-UPLOAD-SPEED, ROLLING-CONTACT, PORTABLE-CORE-IDENTITY,
ATTRACT-DEMO. No M4 tag, reset, spending or provider change is authorized.

**5 October 2026: AUDIO-ONE-PLAYER is accepted (tier 1, #52) and integrated by merge commit.**
Native audio now follows the whole one-player game: every race song on all 45 tracks with the
race's measured loading, the race's surface, landing, clock and HUNTER effect sounds, the stunt
result's tally, the medal award and the eight gold endings with their own sound sets (driver 51
for the endings), HUNTER's ending and the soft reset's boot, and the title set's reloads. Native
cues equal the original's line for line on 60 captured schedules (all 45 tracks' six-race runs,
a lap race, stunt events, awards, endings, two HUNTER tags, and `all-gold`'s 25 completions with
one race start and the reset delay from the capture) and on R-0076's seven. Given the original's
port writes the native IPL, driver and DSP reproduce four full captures write for write and pair
for pair, `all-gold` included (27,413,906 pairs). Anchored PCM is measured, not exact (D-0010):
11,496 of 11,526 commands over the 44 track runs reach the driver in the original's frame, median
level differences 0.13-0.34 dB (0.11-0.47 dB over the ten measured schedules of R-0077's table). Fresh-process saves continue exactly (37 new, R-0076's 23). The
eleven frozen race gates and the race equivalence sweep against main (0 differences in 2,387,105
updates) pass. Pack profile v34 adds the award's and endings' sets.
[R-0077](../docs/research/R-0077-one-player-audio.md) and [AUDIO-ONE-PLAYER](AUDIO-ONE-PLAYER.md)
define the domain and limits: an upload's length varies with the sound processor's state, so a
race's start can differ by a frame from the measured table (D-0010's new section); 2P, VS,
league, OPTIONS and the demo still stop the cued producer. The live check found every sound 17
frames late; the app now drops output more than four frames behind the game to two behind (a host
policy), and the new `app-release` preset is the build to play: the user's third run, HILL CLIMB
on a gamepad, "works perfectly" with 44 ms queued at its end. Next ready: CLASSIC-PAUSE-MENU,
AUDIO-UPLOAD-SPEED, ROLLING-CONTACT, PORTABLE-CORE-IDENTITY, ATTRACT-DEMO. No M4 tag, reset,
spending or provider change is authorized.

**3 October 2026: AUDIO-ONE-PLAYER checkpoint at `6aeee3d` on `task/audio-one-player`
(pushed, no pull request yet).** Resume in `.worktrees/audio-one-player` from the checkpoint
section of [AUDIO-ONE-PLAYER](AUDIO-ONE-PLAYER.md): the race's loading follows its song (measured table by
track and song counter), native plays all six race songs on the five menu tracks with pack
v33, and native cues equal the original's on six captured schedules. Still open: three race
effects, the stunt result's sounds, the award/ending/title-reload sessions, HILL CLIMB's
loading, native-symbols regeneration, R-0077, measurement, continuation, gates, review and
the PR. Captures and scripts are in main `local/evidence/audio-one-player/`.

**2 October 2026 05:42 UTC: [AUDIO-ONE-PLAYER](AUDIO-ONE-PLAYER.md) is claimed** on `task/audio-one-player`
in `.worktrees/audio-one-player` from main `df0bf14`, after verifying PR #51's merge, main
equal to `origin/main` and the AUDIO-FIRST-RACE closeout. Claude Fable 5.1 is the primary; the
task's children and its reviewer stay on Anthropic (D-0004). Weekly usage at claim 16%
(checkpoint boundary 36%, standing rule 80%). Evidence goes to main
`local/evidence/audio-one-player/`. No M4 tag, reset, spending or provider change is authorized.

**2 October 2026 Sydney: AUDIO-FIRST-RACE is reviewed and live-checked on [PR #51](https://github.com/malmazuke/unirally-reconstruction/pull/51).**
Native audio now runs from power-on through 1P setup, the first DRAGSTER race,
its pause menu and result, and the menus after it. The front end and race engine
report each frame's sound queue work; the audio side delivers it at declared
frame-anchored clocks ([D-0010](../docs/decisions/D-0010-frame-anchored-sound-commands.md)). Native cues equal the
original's line for line on nine captured schedules, and every command reaches
the driver in the original's frame. PCM is measured, not exact, after the first
anchored command: median per-20 ms level differences are 0.00-0.48 dB. Given
the original's port writes, the driver and DSP are exact.
Nineteen fresh-process saves continue exactly, including saves inside both sound loads.
On source `21827fb`, all eleven frozen race gates pass with 6,023 restores. The race
equivalence sweep against main finds 0 differences in 2,387,105 updates, and the
front-end sweep finds 174 of 174 schedules equal. The v1 contracts and macOS/Ubuntu CI
with Linux sanitizers also pass. The DRAGSTER fuzz gate fails on main too; it is a
recorded non-pass with its own follow-up. A fresh Claude Opus 5.5 reviewer accepted
`21827fb` after two rounds of changes. In a visible
controller run the user heard music, menu effects and race sound "as expected".
They asked whether menu sounds lag slightly; native commands match the original's
frames, so any remaining delay is the declared host output latency.
[R-0076](../docs/research/R-0076-first-race-audio.md) and [AUDIO-FIRST-RACE](AUDIO-FIRST-RACE.md) define the domain.
Audio stays opt-in with a v32 pack. Later races, other tracks and modes stop the
cued producer. Verify main `artifacts/audio-first-race-integration/closeout.json`, then claim
[AUDIO-ONE-PLAYER](AUDIO-ONE-PLAYER.md). No M4 tag, reset, spending or provider change is authorized.

**2 October 2026 Sydney: AUDIO-TITLE-MENU has passed its bounded live product check on [PR #50](https://github.com/malmazuke/unirally-reconstruction/pull/50).**
The user heard menu music and navigation sounds in a visible unscripted run.
The Xbox controller supplied 377 sampled input updates and 32 menu navigation
changes; SDL delivered 964,841 nonzero stereo pairs. The run also reported
265,848 underrun pairs. This is audible title/menu acceptance, not continuous
sound after every menu exit: the bounded producer stops on exits other than
HUNTER, and the aggregate log does not isolate the shortfall's cause. Source
`42d2cc8` has accepted tier-1 independent re-review, exact original/native
menu/HUNTER/warm-return audio, passing eleven frozen race gates with 6,023
restores, app/presentation checks and hosted macOS/Ubuntu checks including
Linux sanitizers. Local macOS sanitizer execution timed out. [R-0075](../docs/research/R-0075-title-menu-audio.md)
and [AUDIO-TITLE-MENU](AUDIO-TITLE-MENU.md) define the precise domain. Audio remains opt-in
with a v31 pack; other soundtrack and live device saves are outside this result.
Finish final-tip CI/comments and PR merge if still open; otherwise verify main's
`artifacts/audio-title-menu-integration/closeout.json`, synchronized `main` and
cleanup. Then claim [AUDIO-FIRST-RACE](AUDIO-FIRST-RACE.md): continuous native audio through
ordinary 1P setup, first DRAGSTER race/result and return. No M4 tag, reset,
spending or provider change is authorized by this task.

**30 September 2026 UTC: [AUDIO-DECISION](https://github.com/malmazuke/unirally-reconstruction/pull/49) defines the next native audio outcome.**
The stale STUNT-EVENTS queue entry is reconciled: STUNT-EVENT-RACE (#39),
STUNT-RESULT (#40) and STUNT-HUD (#42) already delivered the nine tour stunt
scenarios within R-0066/67/68's bounded domain. This adds no stunt accuracy claim.
[D-0009](../docs/decisions/D-0009-native-audio.md) chooses native sound command producers, a recovered
C++ driver/sequencer, identified local score/sample data and an isolated DSP
model. Three cold PAL schedules reproduce 2,000 callback audio frame rows
exactly; two instrumented schedules preserve their original state/A/V digests
([R-0074](../docs/research/R-0074-audio-foundation.md)). The app remains silent. Raw DSP PCM/APU observation
and implementation belong inside the next tier-1 capability,
[AUDIO-TITLE-MENU](AUDIO-TITLE-MENU.md): audible title/menu music and navigation effect.
Verify AUDIO-DECISION's PR and main `artifacts/audio-decision-integration/closeout.json`
then follow that task's first experiment. No reset, spending or milestone tag.

**30 September 2026 UTC: LEAGUE is reviewed and integrated by [PR #48](https://github.com/malmazuke/unirally-reconstruction/pull/48).** The native first CRAWLER tour matches five played totals and scored continuation. Six frozen schedules pass 100 exact league projections and 59 pictures (56 exact, three frozen 14-pixel residuals); eleven earlier race contracts, both v1 presentation contracts and 542 synthetic checks pass on the recorded implementations. Fresh tier-1 review accepts `fcabf53` and closes the live-input evidence finding. The visible desktop run completes five events with no pose fallbacks; normal sampled B input separately cancels the demo. Hosted macOS/Ubuntu checks pass on the implementation; local sanitizer execution times out. [LEAGUE](LEAGUE.md) and R-0073 define the domain. Main `artifacts/league-integration/closeout.json` holds final-tip checks, merge, synchronized main and cleanup. Weekly usage last 10% from 0% startup, boundary 20%, no reset/spending. Next coverage outcome: STUNT-EVENTS for the four stunt tracks, using paired BOWL evidence here only as a starting domain.

**Status on 30 September 2026 UTC (OPTIONS validated, PR #46 integration):**
[OPTIONS](OPTIONS.md) has a validated native source candidate at `7d13924`;
the independent tier-1 review accepted the preceding behavior head.
Its 11 frozen race gates, 19 focused PAL menu comparisons, full 540-check
synthetic suite, v1 presentation contracts, pack check and hosted macOS/Ubuntu
checks pass; the local macOS sanitizer runtime remains unavailable. If
[PR #46](https://github.com/malmazuke/unirally-reconstruction/pull/46) is still
open, finish its documentation-only exact-tip review and checks, read all
comments, merge with a merge commit, synchronize local `main`, and write the
ignored `artifacts/options-integration/closeout.json`. If it has merged,
verify that closeout and local/remote `main` equality. [R-0072](../docs/research/R-0072-options.md)
defines the tested domain and residuals. The next roadmap outcome after
integration is LEAGUE, which owns played tournament scoring. Do not claim
that path from OPTIONS' first-slot setup evidence.

**Status on 30 September 2026 UTC (OPTIONS continuation):** the user explicitly
overrode OPTIONS' percentage usage boundary and requested work through task
completion. Continue the same `codex/options` task from its pushed branch and
ignored evidence, subject to actual provider availability and the separate
no-reset/no-spending rule. Native league save and three settled RECORDS detail
screens are partly implemented; TRACK RECORDS, varied data and detail timing
remain before review and integration. The task record and R-0072 have the exact
scope and next experiment.

**Status on 29 September 2026 22:40 UTC (OPTIONS resource handoff):**
[OPTIONS](OPTIONS.md) remains claimed and incomplete on pushed branch `codex/options`
in `.worktrees/options`, with ignored PAL evidence under main's `local/evidence/options/`.
The latest committed source slice implements the OPTIONS/RECORDS menu shell,
player name edit and DEFINE PLAYER reset; DEFINE LEAGUE and four RECORDS details
are still pending. The task record and [R-0072](../docs/research/R-0072-options.md)
hold the exact captures, source commits, tests and next experiment. The task
reached its D-0004 80% weekly-used discretionary boundary from a 60% start;
no reset or override is authorized as of this handoff. Do not accept, review,
open a PR for, or automatically dispatch a separate replacement task for this
partial capability. Resume this same task when capacity or explicit authority
is available.

**Status on 29 September 2026 UTC (OPTIONS claimed): continue
[OPTIONS](OPTIONS.md) in `.worktrees/options` from merged TWO-PLAYER-VS `f2da955`.**
PR #45's ignored closeout verifies final-tip CI, local `main` synchronization and cleanup.
The new task has frozen cold PAL paths for every OPTIONS top-level choice and the four
RECORDS categories, plus confirm/cancel warning variations. [R-0072](../docs/research/R-0072-options.md)
holds the exact tested domain and next experiments: name completion, populated removal,
league slots and populated record views before implementation. The first OPTIONS claim has
a 60% weekly-used baseline and 80% discretionary boundary under D-0004; 61% was used at the
first checkpoint. No reset is authorized. The primary owns its isolated checkout and the
main checkout owns ignored `local/evidence/options/` and `artifacts/options-integration/`.

**Status on 29 September 2026 UTC (TWO-PLAYER-VS reviewed on PR #45):** the
native source/map commit `1191408` has accepted tier-1 independent review,
11/11 frozen private comparisons, a 539/539 app-debug synthetic suite and green
hosted macOS/Ubuntu checks. The local macOS sanitizer suite timed out and is
recorded as such. [TWO-PLAYER-VS](TWO-PLAYER-VS.md) has the precise tested domain,
residuals, evidence and closeout procedure. If [PR #45](https://github.com/malmazuke/unirally-reconstruction/pull/45)
is open, finish its exact-tip record-only review/checks, merge commit and local
cleanup. If it has merged, verify its ignored `artifacts/two-player-vs-integration/closeout.json`
and synchronized `main`. Then claim OPTIONS before LEAGUE: its menu navigation
and records presentation are the smaller independent outcome, while LEAGUE adds
the six-player tournament state machine. No new task should spend this task's
remaining review and recovery reserve; the next claim gets its own D-0004
baseline.

**Status on 29 September 2026 UTC (TWO-PLAYER-VS claimed): continue
[TWO-PLAYER-VS](TWO-PLAYER-VS.md) in `.worktrees/two-player-vs` from the
ATTRACT-DEMO merge `5df56c6`.** PR #44 is merged and its ignored closeout confirms
final-tip CI, local `main` synchronization and cleanup. The new task's first
experiment is a fresh PAL capture of the 2P and VS selections through first race
entry, beginning with the existing first-screen reconnaissance and the static
listing's unknown `$80:BCBF` and `$80:BF49` entries. Its task record holds the
scope, tier, usage boundary, branch and exact next step.

**Status on 29 September 2026 UTC (ATTRACT-DEMO reviewed, merge pending): finish
[PR #44](https://github.com/malmazuke/unirally-reconstruction/pull/44) from the claimed
task branch `task/attract-demo` in `.worktrees/attract-demo`.** The second idle
cycle now reaches one-view track 3 and returns to the menu with the normal
path's 1,901 projected race rows, 42 demo/camera fields and 22 retained pictures
equal to the PAL reference. Three pad variations - A at 5000, port 2 B at
5200 and Left after the warning threshold at 6400 - match their projected
state, full 42-byte trailers and retained return pictures
([R-0070](../docs/research/R-0070-attract-demo.md)). The corrected source and
static map at `97a6098` have an accepted independent tier-1 review, 11 passing
private frozen comparisons, local lab-debug/app-debug suites and passing
hosted macOS/Linux CI. The local macOS sanitizer suite timed out; hosted Linux
sanitizers passed. Next: commit this record-only handoff, get current-head CI,
inspect PR comments, update its body, merge through a merge commit and write
the ignored closeout with actual commit and cleanup. After ATTRACT-DEMO,
the roadmap's next outcome is 2P and VS modes. Task details and usage
boundary are in [ATTRACT-DEMO](ATTRACT-DEMO.md).

**Status on 29 September 2026 UTC (SPLIT-SCREEN-RACE): confirm [PR #43](https://github.com/malmazuke/unirally-reconstruction/pull/43) and its closeout, then claim [ATTRACT-DEMO](ATTRACT-DEMO.md).**
The first idle split ZOOM ZOO race matches the original through its menu return (R-0069);
independent tier-1 review, the eleven private frozen races and source-head macOS/Linux CI pass.
The ignored closeout `artifacts/split-screen-race-integration/closeout.json` in the main checkout
records final-tip CI, the PR merge and local `main` synchronization.
ATTRACT-DEMO starts with the next idle cycle, one-player track 3 by frame 4399. The 2P and VS
selection paths remain after that task. Pack v26 remains the current input.

**From 23 September 2026, integrate through a pull request** (PR-WORKFLOW):
push the task branch, open a pull request from the template, merge with
`gh pr merge --merge` once its checks are green and the review is done. `main`
refuses direct pushes. The checks run on pull requests only.

**Status on 27 September 2026 UTC (STUNT-HUD): start the main menu's other modes
(COVERAGE-ROADMAP: 2P, VS, LEAGUE, OPTIONS, the demo).** The one-player game, stunt events
included, plays natively from power-on (R-0066 to R-0068). Rebuild the pack as v26.

**Status on 27 September 2026 UTC (STUNT-RESULT): start [STUNT-HUD](STUNT-HUD.md), then the main
menu's other modes (COVERAGE-ROADMAP: 2P, VS, LEAGUE, OPTIONS, the demo).** Stunt events play
through from the menus (R-0066, R-0067). Rebuild the pack as v25.

**Status on 27 September 2026 UTC (STUNT-EVENT-RACE): start [STUNT-RESULT](STUNT-RESULT.md), then
[STUNT-HUD](STUNT-HUD.md), then the main menu's other modes (COVERAGE-ROADMAP).** The stunt events
run natively in the race engine (R-0066). Rebuild the pack as v24. The research for the result and
the picture is in `local/evidence/stunt-events/decode/stunt-events.md`.

**Status on 27 September 2026 UTC (FIFTH-WIN-COMPLETION): start the main menu's other modes
(COVERAGE-ROADMAP: 2P, VS, LEAGUE, OPTIONS, the demo).** A fifth-win completion matches the
original (R-0065). A replay manifest can now write cartridge RAM after a frame
(`cartridge_ram_writes`), which is how to reach records the rider's choice would clear.

**Status on 26 September 2026 UTC (HUNTER-ENDING): start
[FIFTH-WIN-COMPLETION](FIFTH-WIN-COMPLETION.md), then the main menu's other modes
(COVERAGE-ROADMAP: 2P, VS, LEAGUE, OPTIONS, the demo).** HUNTER's ending and the soft reset are native
(R-0064). Rebuild the pack as v23. The main menu's code B, Down, L and R reaches HUNTER's ending
from power-on in about 1,300 frames.

**Status on 26 September 2026 UTC (RACE-OFFSCREEN-ARROW): start
[HUNTER-ENDING](HUNTER-ENDING.md), then [FIFTH-WIN-COMPLETION](FIFTH-WIN-COMPLETION.md).** The
race's pictures now match the original's on every compared frame (R-0063). The disk is nearly full
(about 4 GB free on 26 September): keep new captures small.

**Status on 26 September 2026 UTC (FRONT-END-ENDINGS): start
[RACE-OFFSCREEN-ARROW](RACE-OFFSCREEN-ARROW.md), then [HUNTER-ENDING](HUNTER-ENDING.md) and
[FIFTH-WIN-COMPLETION](FIFTH-WIN-COMPLETION.md).** The eight tours' gold endings and the reveal of
new tours are native (R-0062). Rebuild the pack as v22 (`docs/STATE.md`). The fast way to a
completion from power-on is a race quit through its pause menu, then Select + X + R as its result is
left (R-0062); `local/evidence/front-end-endings/decode/all-gold.json` reaches all 25 completions.

**Status on 26 September 2026 UTC (RACE-RIDERS-OPPONENTS): start
[FRONT-END-ENDINGS](FRONT-END-ENDINGS.md), then [RACE-OFFSCREEN-ARROW](RACE-OFFSCREEN-ARROW.md).**
Every rider now races against every opponent the one-player menus choose (R-0061). The app shows
a notice in 1P only for a stunt event. Rebuild the pack as v21 (`docs/STATE.md`).
`local/evidence/race-riders-opponents/race/pictures.py` compares a race's pictures with a
`track_reference` capture for any pairing.

**Status on 26 September 2026 UTC (RACE-PAUSE-EXITS): start
[FRONT-END-ENDINGS](FRONT-END-ENDINGS.md).** The race's pause menu now ends a one-player race
through the menus (R-0060). Then the main menu's other modes (COVERAGE-ROADMAP).

**Status on 26 September 2026 UTC (FRONT-END-TOUR-END): start
[RACE-PAUSE-EXITS](RACE-PAUSE-EXITS.md).** A tour's completion shows the medal award and comes back
to PICK TOUR and PICK TRACK, frame-exact (R-0059). Still to do on the tour's end: the gold medal's
endings and the reveal of newly opened tours (R-0059 "Not recovered"). Rebuild the pack as v20
(`docs/STATE.md`).

**Status on 26 September 2026 UTC (FRONT-END-LAP-RESULT): start
[FRONT-END-TOUR-END](FRONT-END-TOUR-END.md), then [RACE-PAUSE-EXITS](RACE-PAUSE-EXITS.md).** After
every race the app starts (MIKE against BRONSEN, not the stunt event) the menus take over, frame-exact, and the records match the original's cartridge RAM (R-0057, R-0058).
Next is a tour's completion: the award screen, the endings, the unlocks and PICK TOUR's reveal.
Captures and a decode are ready in `local/evidence/front-end-tour-end/`. Rebuild the pack as v19
(`docs/STATE.md`).

**Status on 25 September 2026 UTC (FRONT-END-1P-CONTINUATION): start
[FRONT-END-LAP-RESULT](FRONT-END-LAP-RESULT.md).** After a one-run race the menus take over,
frame-exact, and the records match the original's cartridge RAM (R-0057). Next is the lap race's
result (`$80:8D6E`, the lap graph), so that a whole tour's races come back to PICK TRACK, then
the tour's end. The method: `local/evidence/front-end-1p-continuation/compare.py` (the native
race between the menus) and `sram.py` (the records). Rebuild the pack as v18 (`docs/STATE.md`).

**Status on 26 September 2026 UTC (FRONT-END-1P-SETUP accepted): start
[FRONT-END-1P-CONTINUATION](FRONT-END-1P-CONTINUATION.md).** 1P now runs from power-on through
the four setup screens to the race, frame-exact. Next is what follows a race: the result's way back
into the tour, the next track, the tour's end and unlocks. The method is the same: every-frame
captures and per-frame work RAM, then `local/evidence/front-end-1p-setup/compare.py` against
`front_end_runner`. Rebuild the pack as v17 (`docs/STATE.md`).

**Status on 26 September 2026 UTC (FRONT-END-MAIN-MENU accepted): start
[FRONT-END-1P-SETUP](FRONT-END-1P-SETUP.md).** The app starts at power-on and matches the
original to the main menu's choice. The 1P screens come next, then the continuation after a
race. The method is FRONT-END-MAIN-MENU's: every-frame captures and per-frame work RAM, then
`compare.py` against `front_end_runner`. Rebuild the pack as v15 (`docs/STATE.md`).

**Status on 25 September 2026 UTC (COVERAGE-ROADMAP accepted): start
[FRONT-END-MAIN-MENU](FRONT-END-MAIN-MENU.md).** The roadmap orders the work toward the whole
game natively (the user's goal): the main menu, the 1P setup, the 1P continuation, the result
icons, the split-screen race, the demo, 2P and VS, OPTIONS and LEAGUE, the stunt events, then
audio after a decision. Take them in order; queue each next task's record when the one before
it closes. ROLLING-CONTACT stays ready.

**Status on 25 September 2026 UTC (RESULT-TITLE-GLYPHS accepted): write the coverage roadmap.**
The user's goal is the whole game natively, menus and all, and they asked for tasks to follow
one another. Inventory what the native game lacks against the original, using the static code
map's uncovered routines and M4's scope (stunt events, the result screen's icons, menus and tour
progression, two players, audio). Record the roadmap and queue its first tasks, then take them
in order. ROLLING-CONTACT stays ready.

**Status on 25 September 2026 UTC (NATIVE-READABILITY accepted): start
[RESULT-TITLE-GLYPHS](RESULT-TITLE-GLYPHS.md).** NATIVE-READABILITY's three parts are
integrated: the rules and the address index, the simulation split by system, and the
presentation split by concern. No function in `src/core` exceeds 80 lines. Follow
`src/core/README.md` "How this code is written" in every task that touches `src/core`; for a
behaviour-neutral refactor, the task record's evidence tools (`equivalence.py`,
`corruption.py`, `verify_split.py`, `citations_kept.py`) are the oracle.

**Status on 25 September 2026 UTC (NATIVE-READABILITY part 2): continue
[NATIVE-READABILITY](NATIVE-READABILITY.md) with part 3 (tier 2: presentation and the runners).**
Part 2 (the simulation, split by system and rewritten) is reviewed and integrated by pull
request. The record's handoff lists part 3's eight functions and the checks: `equivalence.py`
with pictures, the v1 contracts, then `gates.sh`. RESULT-TITLE-GLYPHS stays next after this task.

**Status on 25 September 2026 UTC (NATIVE-READABILITY part 1): continue
[NATIVE-READABILITY](NATIVE-READABILITY.md) with part 2 (tier 1, the simulation).** Part 1
(rules, `src/core/.clang-format`, the native-symbol index) is reviewed and integrated by pull
request #23. The record's handoff has the first step (the reward queue) and the checks
(`local/evidence/native-readability/equivalence.py` against the frozen base binaries, then
`gates.sh`). RESULT-TITLE-GLYPHS stays next after this task.

**Status on 25 September 2026 UTC (after HUNTER-EFFECTS, user request): claim
[NATIVE-READABILITY](NATIVE-READABILITY.md) next, before RESULT-TITLE-GLYPHS.** The user found
the recovered C++ reads as annotated assembly; D-0003 is updated with measurable rules. Three
parts, one pull request each: rules, `.clang-format` and the address-to-native-symbol index
(tier 2); the simulation (tier 1); presentation (tier 2). No behaviour or format change.

**Status on 25 September 2026 UTC (end of HUNTER-EFFECTS): HUNTER-EFFECTS is accepted; claim
[RESULT-TITLE-GLYPHS](RESULT-TITLE-GLYPHS.md) next.** All 36 race tracks match the original; the
HUNTER tag effects are simulated and drawn. Pack v14; other tracks' states are `URTRnn06`. Live
play needs pack v14.

**Status on 25 September 2026 UTC (end of TILE-PAIRS-8-12-26): TILE-PAIRS-8-12-26 is
accepted; claim [HUNTER-EFFECTS](HUNTER-EFFECTS.md) next.** The loop and tile pairs 8, 12 and
28 are recovered; 35 of 36 race tracks match. Pack v13; other tracks' states are `URTRnn05`.
Live play needs pack v13. `coverage static-map` needs the four raw coverage files STATIC-CODE-MAP
names, each after its own `--coverage`, from the main checkout's `local/evidence/`.

**Status on 24 September 2026 UTC (end of LOCKED-TOURS): LOCKED-TOURS is accepted; claim
[TILE-PAIRS-8-12-26](TILE-PAIRS-8-12-26.md) next.** Every track is reachable in the laboratory
(`capture --unlock-tours`); pack v12; other tracks' states are `URTRnn04`. Live play needs pack v12.

**Status on 24 September 2026 UTC (end of RACE-FINISH-BREADTH): RACE-FINISH-BREADTH is
accepted; claim [LOCKED-TOURS](LOCKED-TOURS.md) next.** New tracks now match the original
through their finishes and one-run results; `track_reference` compares through the result
load and `capture --hold` takes a schedule.

**Status on 24 September 2026 UTC (end of RACE-GUARDS): RACE-GUARDS is accepted; claim
[RACE-FINISH-BREADTH](RACE-FINISH-BREADTH.md) next.** All 16 cold-start race tracks now
play without a native guard; their finishes and result loads are the next comparison.
Other tracks' states are `URTRnn03` (836 bytes); pack v11 is unchanged.

**Status on 24 September 2026 UTC (end of SPECIAL-TILE-RESPONSE): SPECIAL-TILE-RESPONSE is
accepted; claim [RACE-GUARDS](RACE-GUARDS.md) next.** Its record has the scope, the stops
and the first command. **Live play needs pack v11** (`local/classic-pal-crawler-tracks-v11.pack`
in the main checkout); rebuild `app-debug` after pulling, since a stale build refuses it. The
user asked (24 September) for tasks to follow one another, each closed out fully through its
pull request, until 50% weekly usage or the five-hour limit; the goal is a fully playable
native Unirally (all tracks, stunt mode, menus).

**Status on 23 September 2026 UTC (end of the TRACK-BREADTH session): TRACK-BREADTH is
accepted; claim [SPECIAL-TILE-RESPONSE](SPECIAL-TILE-RESPONSE.md) next, after the weekly
reset on 2026-09-24T08:00Z or on an explicit user override** (weekly usage was 96%). Its
record has the scope, the stops to recover, the inputs and the exact first command. The other
follow-ups are listed in TRACK-BREADTH's handoff; each is its own task.

Before any build in the main checkout, pull and rebuild `app-debug`: live play needs the v10
pack (`local/classic-pal-crawler-tracks-v10.pack`, already there), and a stale build refuses
it. The paragraphs below are the history of this session's parts.

**Status on 23 September 2026 UTC (after TRACK-BREADTH part 3): TRACK-BREADTH
is in progress; continue it.** Part 3 is reviewed and merged by pull request
(closeout `artifacts/track-breadth-part3-integration/closeout.json` in the main
checkout). Pack profile **v10** carries the 16 cold-start race tracks, and native
starts any of them by id (`--start classic.track.NN`, `frontend run --track NN`)
on its own scenario. Eight match the original over about 1,500 released-controller
updates. Of the other eight, seven stop at a native guard and PINGPONG diverges first;
some exact tracks also reach a guard later in a race, so play can abort (CROCK and
WARIO PAINT at the special tile, HYBRID at `inverted AI marker is unrecovered`). **Live play needs the v10 pack**:
`local/classic-pal-crawler-tracks-v10.pack` is in the main checkout; rebuild
`app-debug` after pulling, since a stale build refuses it. The user played EAST
(`--track 33`) and LOOPER (`--track 10`) live with a gamepad after the merge: a full
race, the result screen and Race Again on each, with no stop. CROCK, WARIO PAINT and
HYBRID stop later in a race even with the controller released. The user saw two
faults in that play. The LOOPER one is fixed (the BG1 picture did not wrap past the
playfield's right edge, R-0046 observation 17), and so is the result title, which now
names the track (observation 18; checked on EAST's and FLAT FUN's original results;
b, h, i, j, k, q, v, w, x, y, z and the digits follow the font's layout, not yet
compared). Still open: the
hint caption's display timing: every 60 updates native's caption differs from the
original's for one frame (LOOPER from update 1,172, HYBRID 1,352). Next, in order of
reach: the special-tile response (7 of 16 compared races stop there inside their
windows, and CROCK and WARIO PAINT just after), HYBRID's `inverted AI marker is
unrecovered` guard at update 2,053, INFINITY's checkpoint guard, PINGPONG's
`opponent.response_b`, then the five locked tours.

**Status on 23 September 2026 UTC (after TRACK-BREADTH part 2): TRACK-BREADTH
is in progress; continue it.** Part 2 is reviewed and merged by pull request
(closeout `artifacts/track-breadth-part2-integration/closeout.json` in the main
checkout): `track_reference sweep` captures the 20 cold-start tracks through the
menu and compares them with native; 6 match exactly over about 1,500
released-controller updates ([R-0046](../docs/research/R-0046-track-breadth-matrix.md)
observations 6-11 and the matrix). Next: make the race scenario data (mode, laps,
initialization frame per track), a pack profile with the reachable tracks' entries,
and `--track <id>` in the runner and app; then the special-tile response, the most
common stop. Carry forward: the match column is for a released controller only, and
five tours are not on the cold-start menu.

**Status on 23 September 2026 UTC (after TRACK-BREADTH part 1): TRACK-BREADTH
is in progress; continue it.** Part 1 is reviewed and merged by pull request
(closeout `artifacts/track-breadth-part1-integration/closeout.json` in the main
checkout): the 45-stream inventory, the general tile producer, four more
playfield shapes and the native idle matrix
([R-0046](../docs/research/R-0046-track-breadth-matrix.md)). Next is the
reference side: capture track 2 through the menu (Down twice on PICK TRACK),
write a generic 742-byte projection, and fill the match column; the exact
command is in the record's handoff. Carry forward: **"completes 1,200 updates"
is not a match**, every track so far runs on ZOOM ZOO's scenario; and the four
new shapes are static readings until a capture executes them. Usage: claimed at
90% weekly on the user's override; later sessions start after the reset on 24
September 08:00Z unless the user overrides again.

**Status on 23 September 2026 UTC (after STATIC-CODE-MAP): no task is
active; TRACK-BREADTH is ready and next, after the weekly reset on 24
September 08:00Z or an explicit user override.** STATIC-CODE-MAP is reviewed
and integrated (Claude Opus 5.5, claimed at 89% weekly on the user's override;
report `a17e77a` on `review/static-code-map`, should-fix items applied);
closeout `artifacts/static-code-map-integration/closeout.json` in the main
checkout. Before designing any capture, read `docs/map/static/code-banks.md`.
Also run `coverage disassemble --out artifacts/static-map/ --coverage <the four
raw captures>` for the listing; the paths are in the STATIC-CODE-MAP handoff,
under `local/evidence/` in the main checkout. Three things to carry forward:
**the unknown share is 40.4%**, above D-0008's trigger, so extend the map with
dynamic evidence, not more heuristics; **`labels.json` follows the records**,
so regenerate the tracked static map when a record cites new code-bank
addresses; and an `inferred` routine is a static reading, never gameplay
evidence.

**Status on 22 September 2026 UTC (after CLASSIC-SPLIT-TIME): no task is
active; STATIC-CODE-MAP is next under D-0008, after the weekly reset on 24
September 08:00Z or an explicit user override.** CLASSIC-SPLIT-TIME is
reviewed and integrated (approved at the first round, report `a7cfc6b` on `review/classic-split-time`, five should-fix items applied at `e225bfd`); closeout
`artifacts/classic-split-time-integration/closeout.json` in the main checkout.
The centred HUD fields now show crossing times and signed splits as the
original does ([R-0044](../docs/research/R-0044-classic-split-time.md)); the
only declared omission left on an ordinary race frame is the off-screen rider
arrow. Two things to carry forward: **the split reads the clock before the
update's own tick**, which is invisible on four updates in five and was
settled by checking every capture's WRAM (`split_probe.py`) before writing
code; and **this host's ASan runtime hangs at startup since the macOS 27.0 /
Xcode 26.1.1 update**, so `lab-sanitize` and `app-sanitize` are unavailable
locally until a one-line ASan program runs again - record them as unavailable,
never as passed, and cite the hosted Linux job. Usage: the task ran from 80%
to about 88% weekly all-models (account-wide, another session was writing
D-0008's records at the same time); the reserve floor was crossed on the
user's instruction, recorded in the task record.

**Status on 22 September 2026 UTC: no task is active; CLASSIC-SPLIT-TIME is
ready and deliberately not started.** This session (Claude Fable 5.1, a
within-provider model change from the Opus 5 sessions before it) came to pick
the next task and sampled usage first, as D-0004 requires: weekly all-models
**79%** at 10:13Z against the 80% review/recovery reserve, resetting
**2026-09-24T08:00Z**. CLASSIC-RACE-HUD cost eleven points with four returned
review rounds, so starting a task on the last point would have breached the
reserve at its first experiment. The next session claims
[CLASSIC-SPLIT-TIME](CLASSIC-SPLIT-TIME.md) - the original's signed split time
in the two centred cells during the race, the larger of the two omissions
CLASSIC-RACE-HUD declared - **after the reset, or on an explicit user
instruction to ignore the boundary** (as D-0004 records once for M4-16). The
record carries the scope, the acceptance table, the scripts to reuse and the
exact first command; sample fresh usage at claim and write it into the record.
Also done this session: the user's records-only commit `60f8f5c` was pushed
(main had been one ahead of origin) and CLASSIC-RACE-HUD's record status and
integration section were rolled forward from its closeout, which the record had
still listed as "to be recorded".

**Status on 22 September 2026 UTC (later session): CLASSIC-SPLIT-TIME is in
progress in `.worktrees/classic-split-time` (claimed about 10:45Z on the user's
instruction; that session owns its record, registry row and closeout). After
it is integrated, claim [STATIC-CODE-MAP](STATIC-CODE-MAP.md), after the weekly
reset on 2026-09-24T08:00Z or on an explicit user override.** This session (Claude Fable
5.1) answered the user's question about how much of the game is reconstructed
(measurements in [D-0008](../docs/decisions/D-0008-static-map-track-breadth-review-tiers.md)
and `docs/STATE.md`) and, on the user's direction, recorded the pivot: a static
annotated code map of banks `$80`-`$83` seeded by the tracked coverage maps
(STATIC-CODE-MAP, tier 2, ready), then a matrix of every track through the
shared engine ([TRACK-BREADTH](TRACK-BREADTH.md), planned; the ROM holds
exactly 45 RNC streams, contiguous in banks `$98`-`$9F`, DRAGSTER first and
ZOOM ZOO second, inventory and regeneration script in the record), and review
tiers by risk (AGENTS.md, `docs/AGENT_WORKFLOW.md`). The user rejected any
execution of original code inside the product; do not re-propose it.
Weekly usage sampled **84%** at 11:20Z, above the 80% floor, so this session
claimed nothing and did no task work; its only commits are records on `main`. At claim:
sample usage, record the tier, and begin with the agreement check in the
STATIC-CODE-MAP record (every observed site must decode identically before any
static inference is added).

**Status on 20 September 2026 UTC (after CLASSIC-RACE-HUD): no task is active;
nothing is blocked. A new session starts from a new user request.**
CLASSIC-RACE-HUD draws the original's in-race HUD - the lap field (`race` on
DRAGSTER, `finish` at the end), the corner clock and both centred finish times -
on the caption's own BG3 layer, replacing the authored bar. No pack change: the
glyphs were already in `presentation.classic.font.v1`, so the profile stays
`classic.pal.crawler.two-tracks.v9`. Closeout
`artifacts/classic-race-hud-integration/closeout.json` in the main checkout.

**Two things from that task are worth carrying forward.** The original's redraw
queue writes at most one HUD field per update, with the left field first, and
every one of the four returned review rounds was about a consequence of it; the
rule and its evidence are in [R-0043](../docs/research/R-0043-classic-race-hud.md).
And the reason each was missed is the same: the kept original pictures step
twenty frames apart, so a sweep over them can score 0 while the updates between
them are wrong. **Capture consecutive originals across every transition a change
recovers**, with `recapture.py`, and probe both tracks - a rule established on
one track was wrong on the other twice.

**Still open from it**, both declared: the off-screen rider arrow, and the
original's **signed split time**, which occupies the two centred cells during
the race (native draws them only at the finish, where they match exactly). The
cheapest next experiment for the split time is an access capture over the
updates on which `$0349` and the opponent's flag are set mid-race.

**Status on 20 September 2026 UTC (after CI-FAST-PATH): no task is active;
nothing is blocked. A new session starts from a new user request.**
CLASSIC-STUNT-NAMES, JEV-JUDGMENT-HARNESS and CI-FAST-PATH are reviewed and
integrated, each accepted conditional only on its recorded final-tip CI and
remote verification; closeouts are
`artifacts/jev-judgment-harness-integration/closeout.json` and
`artifacts/ci-fast-path-integration/closeout.json` in the main checkout, and
CLASSIC-STUNT-NAMES' wherever that session's handoff says. Two harness
changes are now in force: `python3 tools/project.py judge ping|ask|evidence-lint`
asks TypeSafe's Jev a typed question and keeps the answer as an optional check
and an artifact ([D-0007](../docs/decisions/D-0007-advisory-jev-judgments.md);
key in the ignored `.env`, `doctor` reports it as optional); and the hosted
`synthetic.yml` takes a docs-only fast path (about 23 s, still a green run
for the tip, gated on the base commit having a successful run) for pushes
that change only Markdown under `docs/` or `tasks/`, root Markdown or
`.env.example`, and runs the Python tooling tests once per job on the full
path (about 3.3 min). Record-only commits are therefore cheap; code commits
are not, so fold records into the commit they describe where the workflow
allows.
The stunt names took the hint
sentences and the winner, draw and loser lines with them, because all three are
entries of one table; what remains declared from that omission is the start
arrow and ring, the opponent finish time, the off-screen rider arrows, the
animated finish banner and the result art. A new session starts from a new user
request.

**Live play needs a v9 pack.** The build now accepts
`classic.pal.crawler.two-tracks.v9` only, and the launcher selects by profile,
so a v8 pack is refused with the remedy. `local/classic-pal-crawler-two-tracks-v9.pack`
is in the main checkout; to rebuild it,
`python3 tools/project.py content pack --rules tests/manifests/content/classic-crawler-two-tracks-pack.json --out local/classic-pal-crawler-two-tracks-v9.pack`.
Every started task is reviewed, integrated on `main` and accepted conditional
only on its recorded final-tip CI; ZOOM-ZOO-OPPOSING-INPUT's closeout is
`artifacts/zoom-zoo-opposing-integration/closeout.json` in the main checkout,
and ZOOM-ZOO-WINDOW-EFFECTS' is
`artifacts/zoom-zoo-window-integration/closeout.json`.
The "not done" items listed under the closed follow-ups below are declared
omissions kept as future work (authored HUD and result styles, the pack's
alias entries, the register setup behind the window compose rule, the
decorative objects), not unfinished parts of any task. A new session starts
from a new user request; it does not need to resume anything.

**Where local evidence lives now.** The cleanup moved every worktree's
`artifacts/` to `local/evidence/<worktree>/` in the main checkout and every
closeout to `artifacts/<task>-integration/closeout.json` there; `.worktrees/`
holds only live task checkouts. The gate inputs are
`local/evidence/dragster-ordinary-controls/dragster-ordinary-controls/originals`
(DRAGSTER), `local/evidence/m4-16-playable-zoom-zoo/m4-16` (M4-16, including
`boundary-a`/`boundary-b`), `local/evidence/m4-16-rider-art/m4-16-idle/captures`
(idle late start), `local/evidence/m4-15-race-completion/m4-15` with
`local/evidence/m4-15-review/m4-15-review` (M4-15 matrix). The three
opposing-direction races are at
`local/evidence/zoom-zoo-opposing-input/zoom-zoo-opposing-input/originals`. The retention rule
in AGENTS.md says what a closing task must do with its own state. See
[REPO-LOCAL-STATE-CLEANUP](REPO-LOCAL-STATE-CLEANUP.md) for the audit tables
and the deletion log.

**M4-16 is reviewed and integrated on `main`.** Acceptance is conditional on the
final-tip CI and remote verification in the ignored closeout
`artifacts/m4-16-integration/closeout.json` in the main checkout.
Confirm it first. If absent, find the integration commit with
`git log --first-parent main -- tasks/M4-16.md` and its CI with
`gh run list --workflow synthetic.yml --commit <commit>`. M4 is not accepted, no
milestone tag is due, and M4-17 must not be dispatched automatically.

## Provider and review

Claude Opus 5 is the primary under [D-0004](../docs/decisions/D-0004-model-and-usage-budget.md);
independent review is a fresh Opus 5 subagent in an isolated checkout at the
exact candidate. Percentage usage telemetry does exist under this provider and
D-0004's note that it does not is stale: the session tool reports the five-hour
and weekly windows directly, and both belong in the closeout beside the UTC
wall clock. No reset, purchase or provider change is authorized.

## Ready follow-ups

1. **Closed: DRAGSTER live playtest.** DRAGSTER-ORDINARY-CONTROLS' live
   criterion is met: the user played full DRAGSTER races with the keyboard
   (`c36c3e4`) and with the gamepad (`aedc20e`), using jump, brake, Left and
   tricks, through the result and Race Again.

   **Correction to an earlier version of this entry.** It said a DRAGSTER-only
   v1 pack "no longer plays DRAGSTER (the app refuses it up front with the
   remedy)". The app does not refuse it. On 18 September 2026 the user ran
   `frontend run --track dragster --pack local/classic-crawler-dragster.pack`
   and it validated that pack, then silently ran
   `local/classic-crawler-two-tracks-v7.pack` instead and reported the
   substitution as a passing check. The v1 pack cannot play DRAGSTER, which is
   the intended product change, but the launcher substitutes rather than
   refusing, and it cannot tell a typed `--pack` from its own default because
   they are the same path. Recorded with the fix in
   [CLASSIC-PRESENTATION-UNIFICATION](CLASSIC-PRESENTATION-UNIFICATION.md); do
   not restate the refusal claim without running the command.
2. **Closed: ZOOM ZOO opposing-direction input.** The original cannot publish
   them at all: a SNES pad's rocker leaves the port reporting `left & !right`
   and `up & !down`, and on the original, holding Left+Right or Up+Down leaves
   WRAM byte-identical to a released pad. ZOOM ZOO's native path used to pass
   both bits to the engine and diverge from the first update; DRAGSTER already
   dropped them at its call sites. The shared engine now applies the rocker
   once, for both tracks ([R-0041](../docs/research/R-0041-opposing-directions.md),
   [ZOOM-ZOO-OPPOSING-INPUT](ZOOM-ZOO-OPPOSING-INPUT.md)). Three frozen ZOOM ZOO
   originals hold opposing directions over complete races - a 1,000-update
   riding window, both axes together, and the countdown plus the whole result
   screen - and native matches every 742-byte row and restore. Two of them
   reproduce accepted contracts byte for byte (the idle late-start case and the
   M4-16 primary) although their timelines differ, which is the equivalence
   itself. What this game's own branches would do with both bits set stays
   unrecovered: a standard rocker pad, through the audited core, cannot present
   it.
3. **Closed: DRAGSTER window timing and shape** (implementation `788a877`,
   review `9b54c2a` approve, four advisories dispositioned at `598564f`,
   integrated on `main` at `67b0f28` with green final-tip CI on both platforms).
   DRAGSTER-WINDOW-EFFECTS recovers the
   mechanism (R-0040) and draws the countdown, GO and winner windows from the
   original's own per-frame channel-6 table selection, with no pose-pair gate.
   Native's member equals the original's `$11FD` pointer on all 1,922 frames
   from 1533 to 3454. It adds pack profile
   `classic.pal.crawler.two-tracks.v8` (56 entries); a v8 pack is required for
   the new behaviour and the launcher accepts `-v8.pack` beside a v1 pack.
   Of the pixels the change touches, 584,534 of 604,051 now match the original
   against 70,885 before, and the accepted frames are untouched.
   The opponent-won banner after its 120-update counter was recovered by
   the presentation unification below (R-0040, "Established later"). ZOOM
   ZOO's own window content shares the mechanism and is a separate follow-up.
4. **Closed: DRAGSTER 10:00 race limit.** DRAGSTER inherited the limit with the
   shared engine and needed no gameplay change: native matches the original for
   30,554 consecutive updates, with only the two-update SPC700 result-loading
   wait differing (as in ZOOM ZOO). The result screen now writes NO TIME for a
   timed-out player, admitted only with the clock held at 9:59.9. See
   [DRAGSTER-CLOCK-LIMIT](DRAGSTER-CLOCK-LIMIT.md) and R-0039.
5. **Closed: one renderer for both tracks, track content as data.**
   [CLASSIC-PRESENTATION-UNIFICATION](CLASSIC-PRESENTATION-UNIFICATION.md)
   is reviewed (implementation `f8645d7`, rebased onto `main` as `e59744e`; review `a7f26c4`) and integrated, and the user played a full DRAGSTER race with the gamepad on it with 0 fallback frames (`artifacts/play-dragster.json`);
   acceptance conditional on the final-tip CI in the closeout named in
   `docs/STATE.md`. Read the task record's fifth measurement before trusting
   the fourth: the frozen contract race is the continuous-Right replay and
   its inputs are on record, so no recapture was needed. What remains open
   from it, as recorded in its handoff: the authored HUD and result styles,
   and dropping the eight `zoom.*` engine-table aliases in a later pack
   profile. ZOOM ZOO's own countdown and winner windows are done by item 7.

   For a new track or scenario the pattern is now: engine content through
   `zoom_zoo_content` with the track's own overrides, presentation content
   through `classic_race_presentation_content(pack, track)`, and no new
   renderer or loader.
6. **Closed: the countdown windows kept animating through a pause**, found by
   the user playing that build. [DRAGSTER-WINDOW-PAUSE](DRAGSTER-WINDOW-PAUSE.md)
   is reviewed and integrated (approved at `1d37c6a`, report `067dbfe`);
   the windows now follow the original's drivers update by update, with the
   banner's true two-driver rule recovered on the way (the reviewer's odd-length
   pause capture decided it against a plausible wrong reading). To see it:
   pause during the countdown, and the digit disappears until you resume and
   then carries on where it stopped; lose a race and the banner runs from the
   opponent's finish while you ride, which is what the original does.
7. **ZOOM ZOO's countdown, GO and winner windows.**
   [ZOOM-ZOO-WINDOW-EFFECTS](ZOOM-ZOO-WINDOW-EFFECTS.md) binds the window
   family for ZOOM ZOO: the original's `$11FD`, read from the existing M4-16
   captures, runs the same members and drivers as DRAGSTER's with one
   difference, the countdown transition member (5 on ZOOM ZOO, 6 on DRAGSTER,
   from the player's start reflection latched at initialization). Found on
   the way and fixed for both tracks: Start held after a pause resume keeps
   the window off and the look still, and every window member covers both
   riders (the countdown members were drawn under them). To see it:
   the ZOOM ZOO countdown now shows the original's start sign, digits and GO
   letters instead of the authored READY/GO text, and the winner banner runs
   from the first finish. Reviewed (returned once: my first compose rule kept
   the player's object under the countdown windows, which the originals
   contradict; every member covers both riders) and integrated; acceptance
   conditional on the final-tip CI in its closeout.

## Launch recipe

```sh
python3 tools/project.py frontend run --track zoom-zoo --preset app-debug --report artifacts/FRESH-live.json
```

Without `--pack` the launcher selects the newest pack under `local/` that
carries the supported profile (`classic.pal.crawler.two-tracks.v8`), whatever
its file name; `--track dragster` runs DRAGSTER from the same pack through the
same renderer. A typed `--pack` must carry that profile: a DRAGSTER v1 pack or
a v5-v7 pack is refused with both profiles and the remedy in the message, not
substituted. For a first extraction add `--rom` with the private locator's
ROM; it goes to `local/classic-pal-crawler-two-tracks-v8.pack` (a path named
after the profile, so a later bump never finds an old file in its way). To
rebuild over an incompatible pack pass `--rom PATH --replace-pack`, which
moves the old file aside with its bytes intact. The launcher asks the built
app for its supported profiles first, so a build from before a profile bump
is reported as "the build is stale: run `python3 tools/project.py build
--preset app-debug`" instead of as a bad pack. On macOS, disconnect a gamepad
by turning Bluetooth off; the Xbox button opens the Games overlay.
