# Project state

**25 October 2026: GATES-AGAINST-MAIN is accepted (tier 1, #84) and integrated by merge commit.**
Pre-merge gates are one runner, `python3 -m tools.unirally_lab.gates run`
([D-0012](decisions/D-0012-selective-gates-against-main.md)); each task's `gates.sh` and the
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

[GATES-AGAINST-MAIN](../tasks/GATES-AGAINST-MAIN.md) holds the detail.

**27 December 2026: SAVE-IMAGE-REMAINDER-3 is accepted in part (tier 1, #108) and integrated by merge
commit.** [R-0120](research/R-0120-first-race-start.md) moves the first race after power-on to the frame the original starts it on:
- **The rule:** the start follows the end of the race's sound upload, which depends on the running
  sound driver's state. Native asks its own sound model for this one race (D-0010's amendment): the
  app through its audio thread, `front_end_runner` by a silent replay of the menus.
- **Measured:** 527 of 527 corpus starts (484 before), and 488 of 498 other captured timings (412 by
  the table). The review's 255 withheld timings: 254 (248 before).
- **Open:** later races and `--no-audio` keep R-0077's table (right on 157 of 160 later races). The
  league continue screen a frame late is explained and left: native's podium sessions are 12,000 to
  56,000 clocks off, and the effect turns on about 1,300.
- **Found:** the app stops when a 2P or VS race starts on most race tracks, queued as
  [APP-SPLIT-RACE-REDRAW](../tasks/APP-SPLIT-RACE-REDRAW.md). The gate runner carries on when its build of main fails
  ([the task record](../tasks/SAVE-IMAGE-REMAINDER-3.md) has the case).

**13 November 2026: SAVE-IMAGE-REMAINDER-2 is accepted in part (tier 1, #107) and integrated by merge
commit.** [R-0119](research/R-0119-save-image-remainder-2.md) settles three of the five differences R-0117 left in the saved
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
  [SAVE-IMAGE-REMAINDER-3](../tasks/SAVE-IMAGE-REMAINDER-3.md).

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
[R-0118](research/R-0118-opponent-pose-bounds.md) and [OPPONENT-POSE-BOUNDS](../tasks/OPPONENT-POSE-BOUNDS.md) hold the detail.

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
[R-0117](research/R-0117-save-image-remainder.md) and [SAVE-IMAGE-REMAINDER](../tasks/SAVE-IMAGE-REMAINDER.md) hold the detail.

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
[R-0116](research/R-0116-picture-residuals.md) and [PICTURE-RESIDUALS](../tasks/PICTURE-RESIDUALS.md) hold the detail.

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
[R-0115](research/R-0115-cpu-cycle-timing.md) and [CPU-CYCLE-TIMING](../tasks/CPU-CYCLE-TIMING.md) hold the detail.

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
[R-0114](research/R-0114-sound-processor-timing.md) and [SOUND-PROCESSOR-TIMING](../tasks/SOUND-PROCESSOR-TIMING.md) hold the detail.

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
[R-0113](research/R-0113-open-branches.md) and [OPEN-BRANCHES](../tasks/OPEN-BRANCHES.md) hold the detail.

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
[R-0112](research/R-0112-census-remainder.md) and [CENSUS-REMAINDER](../tasks/CENSUS-REMAINDER.md) hold the detail.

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
[R-0111](research/R-0111-save-image-exact.md) and [SAVE-IMAGE-EXACT](../tasks/SAVE-IMAGE-EXACT.md) hold the detail.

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
[R-0110](research/R-0110-app-parity.md) and [APP-PARITY](../tasks/APP-PARITY.md) hold the detail.

**8 November 2026: SDL-MIRROR is accepted (tier 2, #98) and integrated by merge commit.**
GitHub's release downloads answered 504 on and off from about 08:40 UTC, failing the Linux CI job
at whichever app preset's SDL fetch hit one (APP-PARITY's run four times, a manual run on main
once). The lock (`tools/locks/frontend.json`) now lists libsdl.org's copy of the same archive as
`mirror_urls`; FetchContent tries it after GitHub's URL and `URL_HASH` still checks the archive.
[SDL-MIRROR](../tasks/SDL-MIRROR.md) holds the detail.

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
[R-0109](research/R-0109-coverage-census.md) and [COVERAGE-CENSUS](../tasks/COVERAGE-CENSUS.md) hold the detail.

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
[R-0108](research/R-0108-race-branch-remainder.md) and [RACE-BRANCH-REMAINDER](../tasks/RACE-BRANCH-REMAINDER.md) hold the detail.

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
[R-0107](research/R-0107-race-listing-branches.md) and [RACE-LISTING-BRANCHES](../tasks/RACE-LISTING-BRANCHES.md) hold the detail.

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
[R-0106](research/R-0106-app-league-race.md) and [APP-LEAGUE-RACE](../tasks/APP-LEAGUE-RACE.md) hold the detail.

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
[R-0105](research/R-0105-cartridge-option-words.md) and [CARTRIDGE-OPTION-BITS](../tasks/CARTRIDGE-OPTION-BITS.md) hold the detail.

**28 October 2026: TWO-VIEW-POWER-BOUNCE is accepted (tier 1, #90) and integrated by merge commit.**
Under HUNTER's power bounce, both riders of a two-view race (2P, VS, the split demo, a two-view
league race) now land with landing matrix 0, as the original's `$81:94A8-94C3` gives it; in one
view only the player does.
- **Results:** race rows equal to the original past the old divergence on `twop-104`, `vs-124` and
  a new `twop-67` (5,973 of 5,973 each); the one-view `one-88` and the earlier HUNTER races
  unchanged. Full-length pictures 6,100, 6,099 and 6,089 of 6,100 (main 3,083-3,650), the rest
  R-0103's line-113 limit.
- **Time:** about 4 h from claim to merge (D-0013's target 6 h).
[R-0104](research/R-0104-two-view-power-bounce.md) and [TWO-VIEW-POWER-BOUNCE](../tasks/TWO-VIEW-POWER-BOUNCE.md) hold the detail.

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
[R-0103](research/R-0103-split-hunter-pictures.md) and [SPLIT-HUNTER-PICTURES](../tasks/SPLIT-HUNTER-PICTURES.md) hold the detail.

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
[R-0102](research/R-0102-menu-frame-overruns.md) and [PODIUM-RETURN-TIMING](../tasks/PODIUM-RETURN-TIMING.md) hold the detail.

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
[R-0101](research/R-0101-name-check.md) and [NAME-CHECK](../tasks/NAME-CHECK.md) hold the detail.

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
[D-0013](docs/decisions/D-0013-task-time-and-disk-budget.md) sets the rules:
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
[R-0100](research/R-0100-record-screens.md) and [RECORD-SCREENS](../tasks/RECORD-SCREENS.md) define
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
not 7). [R-0099](research/R-0099-podium-audio.md) and [PODIUM-AUDIO](../tasks/PODIUM-AUDIO.md)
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
different. Queued: PODIUM-RETURN-TIMING and PODIUM-AUDIO. [R-0098](research/R-0098-league-tours.md)
and [LEAGUE-TOURS](../tasks/LEAGUE-TOURS.md) define the domain.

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
NAME-CHECK. [R-0097](research/R-0097-menu-input.md) and [MENU-INPUT](../tasks/MENU-INPUT.md) define the domain.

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
[R-0096](research/R-0096-demo-audio.md) and [DEMO-AUDIO](../tasks/DEMO-AUDIO.md) define the domain.

**11 October 2026: ACCESS-REGISTER-ORDER is accepted (tier 2, #75) and integrated by merge commit.**
The access derivation now applies the frame's register stores to its DMA parameter shadow in
instruction order. Before, a store resolved through a pointer reached the shadow after every
direct store of the frame, so a DMA enable stored that way logged the frame's last channel
parameters. Two synthetic tests fail before the fix; the independent review approved. R-0089's corpus re-measured (236 runs): no
record has a resolved register store, every reduced run and R-0093's totals are byte-identical,
so R-0093 stands. [ACCESS-REGISTER-ORDER](../tasks/ACCESS-REGISTER-ORDER.md) has the details.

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
[ACCESS-ROUND-READS](../tasks/ACCESS-ROUND-READS.md) has the details.

**11 October 2026: EVIDENCE-RETENTION frees 88 GiB of disk (131 GB of files) under [D-0011](decisions/D-0011-evidence-retention.md).**
On the user's instruction, captures that no current gate, in-flight task, recently merged task
or tool reference reads are deleted, and their recipes are kept: manifests, capture scripts,
settings, digests, and every file under 1 MiB. 2,594 files in 75 folders went. The 26
gate-read folders, the protected folders and 32 folders without a recognisable recipe stay. A
capture a record cites can be regenerated from its recipe and checked against its digests.
[GATES-AGAINST-MAIN](../tasks/GATES-AGAINST-MAIN.md) is queued (tier 1) to compare changes against accepted native code
rather than stored captures of the original. See [EVIDENCE-RETENTION](../tasks/EVIDENCE-RETENTION.md).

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
from a 2P/VS result, `$77:10B1`'s 57-frame window. [R-0095](research/R-0095-two-human-stunts.md)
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
[R-0094](research/R-0094-name-cheats.md) defines the domain. Pack profile v37.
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
[R-0093](research/R-0093-data-coverage.md) and [DATA-COVERAGE](../tasks/DATA-COVERAGE.md) have the details. It ran beside the
WIPE-RAM/CREDITS-NAME lane, sharing heavy runs through `local/locks/heavy-run.sh`.

**10 October 2026: WIPE-RAM is accepted (tier 1, #69) and integrated by merge commit.**
The main menu's hidden code, Left+A+L+R, now opens the original's WIPE RAM menu instead of a
notice: WIPE RAM shows the warning, Select+Y+A resets the cartridge RAM to its factory state and
any other button cancels; MAIN MENU returns. The reset shares the boot's own wipe, and the app's
save file holds the result. Pack profile v36 adds the menu's and messages' text.

Results: eight captures of the original equal on every compared frame (12,349 frames) and every
sound cue; from three saved images the image after the reset equals the original's byte for
byte; the review's seven withheld captures equal too. Every frozen gate and sweep equals main.
[R-0092](research/R-0092-wipe-ram.md) defines the domain. Next in this session's lane:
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

[R-0091](research/R-0091-mode-audio.md) defines the domain. Queued: DEMO-AUDIO (the idle demos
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

[R-0090](research/R-0090-save-files.md) defines the domain and the limits (a few transient bytes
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

[R-0089](research/R-0089-coverage-gaps.md) has the inventory and a nine-task queue. Next ready:
[SAVE-FILES](../tasks/SAVE-FILES.md).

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
[R-0088](research/R-0088-demo-pictures.md) defines the domain. Next: COVERAGE-GAPS, a fresh inventory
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
[DEMO-PICTURES](../tasks/DEMO-PICTURES.md). [R-0087](research/R-0087-idle-demo-rotation.md) defines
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

[PORTABLE-CORE-IDENTITY](../tasks/PORTABLE-CORE-IDENTITY.md) lists the limits (frozen gates read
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

[R-0086](research/R-0086-rolling-contact.md) and [ROLLING-CONTACT](../tasks/ROLLING-CONTACT.md)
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
[R-0084](research/R-0084-two-human-restart.md), which with
[TWO-HUMAN-RESTART](../tasks/TWO-HUMAN-RESTART.md) defines the domain. Next ready: AUDIO-UPLOAD-SPEED,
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
[R-0083](research/R-0083-split-riders-under-ink.md), which with
[SPLIT-RIDERS-UNDER-INK](../tasks/SPLIT-RIDERS-UNDER-INK.md) defines the domain. Next ready:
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
[SPLIT-RIDERS-UNDER-INK](../tasks/SPLIT-RIDERS-UNDER-INK.md).
[R-0082](research/R-0082-split-captions.md) and [SPLIT-CAPTIONS](../tasks/SPLIT-CAPTIONS.md)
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
now running on as the original's does. [R-0081](research/R-0081-split-race-end.md) and
[SPLIT-RACE-END](../tasks/SPLIT-RACE-END.md) define the domain. Next ready: SPLIT-CAPTIONS,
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
and all one-player screens are unchanged. [R-0080](research/R-0080-split-hud.md) and
[SPLIT-HUD-GAPS](../tasks/SPLIT-HUD-GAPS.md) define the domain. Queued:
[SPLIT-CAPTIONS](../tasks/SPLIT-CAPTIONS.md) (tier 1: rider 1's tutorial hints, the split upload
order, the HUD's layering and lower sign) and [SPLIT-RACE-END](../tasks/SPLIT-RACE-END.md) (tier 1:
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
[SPLIT-HUD-GAPS](../tasks/SPLIT-HUD-GAPS.md). The eleven frozen race gates, the race sweep and 169
of 179 front-end manifests equal main (the other ten differ only in paused pictures and, in one,
the new lower-view byte). [R-0079](research/R-0079-two-pad-pause.md) and
[SPLIT-PAUSE-MENU](../tasks/SPLIT-PAUSE-MENU.md) define the domain;
[TWO-HUMAN-RESTART](../tasks/TWO-HUMAN-RESTART.md) holds the menus after a two-human restart. Next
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
pictures are 400 with the menu open. [R-0078](research/R-0078-pause-menu-picture.md) and
[CLASSIC-PAUSE-MENU](../tasks/CLASSIC-PAUSE-MENU.md) define the domain; split-screen pauses (pad 2,
the pause messages) are the new tier-1 [SPLIT-PAUSE-MENU](../tasks/SPLIT-PAUSE-MENU.md). Next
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
[R-0077](research/R-0077-one-player-audio.md) and [AUDIO-ONE-PLAYER](../tasks/AUDIO-ONE-PLAYER.md)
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
section of [AUDIO-ONE-PLAYER](../tasks/AUDIO-ONE-PLAYER.md): the race's loading follows its song (measured table by
track and song counter), native plays all six race songs on the five menu tracks with pack
v33, and native cues equal the original's on six captured schedules. Still open: three race
effects, the stunt result's sounds, the award/ending/title-reload sessions, HILL CLIMB's
loading, native-symbols regeneration, R-0077, measurement, continuation, gates, review and
the PR. Captures and scripts are in main `local/evidence/audio-one-player/`.

**2 October 2026 05:42 UTC: [AUDIO-ONE-PLAYER](../tasks/AUDIO-ONE-PLAYER.md) is claimed** on `task/audio-one-player`
in `.worktrees/audio-one-player` from main `df0bf14`, after verifying PR #51's merge, main
equal to `origin/main` and the AUDIO-FIRST-RACE closeout. Claude Fable 5.1 is the primary; the
task's children and its reviewer stay on Anthropic (D-0004). Weekly usage at claim 16%
(checkpoint boundary 36%, standing rule 80%). Evidence goes to main
`local/evidence/audio-one-player/`. No M4 tag, reset, spending or provider change is authorized.

**2 October 2026 Sydney: AUDIO-FIRST-RACE is reviewed and live-checked on [PR #51](https://github.com/malmazuke/unirally-reconstruction/pull/51).**
Native audio now runs from power-on through 1P setup, the first DRAGSTER race,
its pause menu and result, and the menus after it. The front end and race engine
report each frame's sound queue work; the audio side delivers it at declared
frame-anchored clocks ([D-0010](decisions/D-0010-frame-anchored-sound-commands.md)). Native cues equal the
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
[R-0076](research/R-0076-first-race-audio.md) and [AUDIO-FIRST-RACE](../tasks/AUDIO-FIRST-RACE.md) define the domain.
Audio stays opt-in with a v32 pack. Later races, other tracks and modes stop the
cued producer. Verify main `artifacts/audio-first-race-integration/closeout.json`, then claim
[AUDIO-ONE-PLAYER](../tasks/AUDIO-ONE-PLAYER.md). No M4 tag, reset, spending or provider change is authorized.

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
Linux sanitizers. Local macOS sanitizer execution timed out. [R-0075](research/R-0075-title-menu-audio.md)
and [AUDIO-TITLE-MENU](../tasks/AUDIO-TITLE-MENU.md) define the precise domain. Audio remains opt-in
with a v31 pack; other soundtrack and live device saves are outside this result.
Finish final-tip CI/comments and PR merge if still open; otherwise verify main's
`artifacts/audio-title-menu-integration/closeout.json`, synchronized `main` and
cleanup. Then claim [AUDIO-FIRST-RACE](../tasks/AUDIO-FIRST-RACE.md): continuous native audio through
ordinary 1P setup, first DRAGSTER race/result and return. No M4 tag, reset,
spending or provider change is authorized by this task.

**30 September 2026 UTC: [AUDIO-DECISION](https://github.com/malmazuke/unirally-reconstruction/pull/49) defines the next native audio outcome.**
The stale STUNT-EVENTS queue entry is reconciled: STUNT-EVENT-RACE (#39),
STUNT-RESULT (#40) and STUNT-HUD (#42) already delivered the nine tour stunt
scenarios within R-0066/67/68's bounded domain. This adds no stunt accuracy claim.
[D-0009](decisions/D-0009-native-audio.md) chooses native sound command producers, a recovered
C++ driver/sequencer, identified local score/sample data and an isolated DSP
model. Three cold PAL schedules reproduce 2,000 callback audio frame rows
exactly; two instrumented schedules preserve their original state/A/V digests
([R-0074](research/R-0074-audio-foundation.md)). The app remains silent. Raw DSP PCM/APU observation
and implementation belong inside the next tier-1 capability,
[AUDIO-TITLE-MENU](../tasks/AUDIO-TITLE-MENU.md): audible title/menu music and navigation effect.
Verify AUDIO-DECISION's PR and main `artifacts/audio-decision-integration/closeout.json`
then follow that task's first experiment. No reset, spending or milestone tag.

**30 September 2026 UTC: LEAGUE is reviewed and integrated by [PR #48](https://github.com/malmazuke/unirally-reconstruction/pull/48).** The native first CRAWLER tour matches five played totals and scored continuation. Six frozen schedules pass 100 exact league projections and 59 pictures (56 exact, three frozen 14-pixel residuals); eleven earlier race contracts, both v1 presentation contracts and 542 synthetic checks pass on the recorded implementations. Fresh tier-1 review accepts `fcabf53` and closes the live-input evidence finding. The visible desktop run completes five events with no pose fallbacks; normal sampled B input separately cancels the demo. Hosted macOS/Ubuntu checks pass on the implementation; local sanitizer execution times out. [LEAGUE](../tasks/LEAGUE.md) and R-0073 define the domain. Main `artifacts/league-integration/closeout.json` holds final-tip checks, merge, synchronized main and cleanup. Weekly usage last 10% from 0% startup, boundary 20%, no reset/spending. Next coverage outcome: STUNT-EVENTS for the four stunt tracks, using paired BOWL evidence here only as a starting domain.

Updated 30 September 2026 UTC (OPTIONS validation complete): the native OPTIONS
menus, player and league editors, and four RECORDS views are validated in the
bounded PAL domain of [R-0072](research/R-0072-options.md). [PR #46](https://github.com/malmazuke/unirally-reconstruction/pull/46)
carries the source and final tracked handoff; the ignored
`artifacts/options-integration/closeout.json` will record integration after merge.
The 466-entry v28 pack, 19 focused comparisons (80 of 85 retained pictures
exact), 11 frozen race regressions, 540 required synthetic checks, two v1
presentation contracts and hosted macOS/Ubuntu checks pass on source `7d13924`.
The independent tier-1 review accepted the preceding behavior head; PR #46
carries the final-tip review. R-0072 states the animated and transition
picture residuals and the projected-SRAM limit. Linux sanitizers pass in hosted
CI; the local macOS sanitizer runtime stalled before tests. LEAGUE's played
tournament scoring is the next roadmap outcome after OPTIONS integration.

Updated 30 September 2026 UTC (OPTIONS continuation): the user overrode this
task's percentage usage boundary and requested continuation to acceptance.
OPTIONS remains active and unaccepted on `codex/options`. Native DEFINE LEAGUE
matches the cold first-slot TONY/COLIN and one-letter T save path; HIGH SCORES,
PLAYER SCORES and GROUP TABLES have matching settled pictures on the recorded
cold or one populated path. TRACK RECORDS and the remaining detail transitions,
varied records and persistence checks remain open. No reset redemption or
purchase was authorized. See [R-0072](research/R-0072-options.md),
[D-0004](decisions/D-0004-model-and-usage-budget.md) and
[OPTIONS](../tasks/OPTIONS.md).

Updated 29 September 2026 22:40 UTC (OPTIONS resource handoff): OPTIONS is
active but unaccepted on pushed branch `codex/options` in `.worktrees/options`.
Its menu shell, player name editor and DEFINE PLAYER removal are implemented in
partial native slices; the league setup and four RECORDS details remain open.
PAL captures now cover a two-member first league's save/name mutation and one
populated TRACK RECORDS and HIGH SCORES case
([R-0072](research/R-0072-options.md)). Weekly Codex usage reached the task's
D-0004 80% discretionary boundary. The last 20% is reserved for review and
recovery; no override or reset was authorized by this handoff. See
[OPTIONS](../tasks/OPTIONS.md) for the exact tested domain and next work.

Updated 29 September 2026 (OPTIONS claim): TWO-PLAYER-VS merged in
[PR #45](https://github.com/malmazuke/unirally-reconstruction/pull/45) at `f2da955`.
The next roadmap outcome, [OPTIONS](../tasks/OPTIONS.md), is active in an isolated checkout.
Cold PAL captures now show its five choices, four RECORDS categories, two destructive
confirmation paths and their cancel controls ([R-0072](research/R-0072-options.md)). No native
OPTIONS behavior is yet accepted. LEAGUE's tournament flow remains next after this task.

Updated 29 September 2026 (TWO-PLAYER-VS, tier-1 review accepted): **the measured
first 2P and VS race, result and continuation paths are native** on
[PR #45](https://github.com/malmazuke/unirally-reconstruction/pull/45).
Two pads select and control distinct riders. The first both-Right DRAGSTER race
returns MIKE/MARTIN totals 0:34.41/0:34.37 at frame 4146, matching the pinned
PAL run. The 2P continuation, VS return after challenger, SELECT TOUR and the
second ZOOM ZOO race's measured pictures have zero differences at their cited
frames ([R-0071](research/R-0071-two-player-versus.md)). The v27 pack has 442
validated entries. Eleven private frozen comparisons, the full app-debug suite,
the independent review and hosted macOS/Ubuntu checks pass at `1191408`.
The local macOS sanitizer suite timed out; hosted Linux sanitizers passed.
The task's exact domain and remaining animated-picture differences are in
[TWO-PLAYER-VS](../tasks/TWO-PLAYER-VS.md). OPTIONS is the next unclaimed
roadmap outcome, ahead of LEAGUE.

Updated 29 September 2026 (TWO-PLAYER-VS claim): ATTRACT-DEMO merged in
[PR #44](https://github.com/malmazuke/unirally-reconstruction/pull/44) at
`5df56c6`; its ignored closeout verifies the final-tip checks and local/remote
main equality. The next roadmap outcome, [TWO-PLAYER-VS](../tasks/TWO-PLAYER-VS.md),
is claimed for fresh PAL capture of both mode paths before native implementation.

Updated 29 September 2026 (ATTRACT-DEMO, review accepted): **the second idle demo
cycle is native through its return, pending PR #44's merge and closeout.** It selects
one-view track 3, rider 6 against rider 1. The normal path's 1,901 projected
race rows and demo/camera fields match the original; 22 sampled pictures
through the menu return differ by zero pixels. Three independently pressed
exits at frames 5000, 5200 and 6400 now agree on projected state, the 42-byte
demo trailer and retained return pictures
([R-0070](research/R-0070-attract-demo.md)). [PR #44](https://github.com/malmazuke/unirally-reconstruction/pull/44)
has an accepted exact-head tier-1 review, 11 passing private frozen comparisons,
local lab-debug/app-debug suites and passing hosted macOS/Linux CI at `97a6098`.
The local macOS sanitizer suite timed out; hosted Linux sanitizers passed.

Updated 29 September 2026 (SPLIT-SCREEN-RACE): **the first idle split-screen demo race is
native and independently reviewed in [PR #43](https://github.com/malmazuke/unirally-reconstruction/pull/43).**
- From power-on, the idle menu starts a two-rider ZOOM ZOO demo. Both native viewports, cameras,
  controls and HUD match the original on 357 retained pictures across 334 frame labels, while
  the race state and second camera/demo fields match all 1,901 measured race frames. Two
  injected human-control variations match 31 original pictures each ([R-0069](research/R-0069-split-screen-race.md)).
- Eleven private frozen ZOOM ZOO and DRAGSTER comparisons and the tier-1 independent review pass
  on source `fed95fa`. Hosted macOS/Linux CI passes there, including Linux sanitizers. A local
  macOS sanitizer CTest timed out, so it is not counted as a pass.
- The next idle cycle, which reaches a one-player track 3, is
  [ATTRACT-DEMO](../tasks/ATTRACT-DEMO.md). The 2P and VS menu paths remain later work. Pack
  profile v26 remains the content input; this task adds no pack revision.

Updated 27 September 2026 (STUNT-HUD): **the stunt events look as the original's do.**
- A stunt event's race picture (the clock counting down, the score and qualifying field, no
  opponent) and HUNTER's NEON stunt event, lit under the rider, are native: every picture of the
  compared stunt races equal ([R-0068](research/R-0068-stunt-hud.md)).
- On NEON the original replaces the HUNTER tag effects with its lighting; native now does too.
- Pack profile **v26** (`content pack --rules tests/manifests/content/classic-crawler-tracks-pack.json
  --out local/classic-pal-crawler-tracks-v26.pack`).

Updated 27 September 2026 (STUNT-RESULT): **the one-player game's stunt events play through from
the menus.**
- After a stunt event the result counts up the player's tricks, shows the score, best and the
  qualifying score, then updates the records and marks the track done on a win, as the original
  does; a stunt win can complete a tour. Against five captures of the original from power-on:
  no state difference, every picture equal, the records equal
  ([R-0067](research/R-0067-stunt-result.md)).
- The app no longer shows a notice for a stunt event. Not yet: its race picture (STUNT-HUD), which
  still shows the race's HUD.
- Pack profile **v25** (`content pack --rules tests/manifests/content/classic-crawler-tracks-pack.json
  --out local/classic-pal-crawler-tracks-v25.pack`).

Updated 27 September 2026 (STUNT-EVENT-RACE): **the stunt events run natively.**
- Each tour's third track, a 45-second solo run for points, now runs in the native race engine
  exactly as the original does, from the start to the result: on seven riding captures and the
  nine tracks' idle captures every race row matches ([R-0066](research/R-0066-stunt-event-race.md)).
- Not yet: its race picture (STUNT-HUD) and its result screen and records (STUNT-RESULT); the menus
  still show a notice for a stunt event.
- Pack profile **v24** (`content pack --rules tests/manifests/content/classic-crawler-tracks-pack.json
  --out local/classic-pal-crawler-tracks-v24.pack`).

Updated 27 September 2026 (FIFTH-WIN-COMPLETION): **a tour completed by its fifth won race matches
the original.**
- Captured from power-on (a DRAGSTER win with CRAWLER's other four tracks written done during the
  race): no state difference and every picture equal through the award and PICK TOUR
  ([R-0065](research/R-0065-fifth-win-completion.md)).
- Native's completion test is now the original's sum of the tour's five done bytes.
- Replay manifests can write cartridge RAM after a frame (`cartridge_ram_writes`), and the
  front-end runner replays such writes (`--record-write`).

Updated 26 September 2026 (HUNTER-ENDING): **the whole one-player game can be finished natively.**
- HUNTER's gold ending shows its newspaper pages, rolled down line by line, and the credits, each
  until a press, then resets to the Nintendo screen with the records kept, as the original does.
- The title's code (Up, Left, Up, R, A) and the main menu's code (B, Down, L and R, straight into
  the ending) work.
- Against captures of the original through the ending and one or two resets: no state difference
  and every picture equal ([R-0064](research/R-0064-hunter-ending-and-soft-reset.md)).
- Pack profile **v23** (`content pack --rules tests/manifests/content/classic-crawler-tracks-pack.json
  --out local/classic-pal-crawler-tracks-v23.pack`).

Updated 26 September 2026 (RACE-OFFSCREEN-ARROW): **the race's pictures match the original's on
every compared frame.**
- The arrow the original draws when the player is behind (not an off-screen indicator: it shows
  whenever the opponent leads, its length the lead) is drawn.
- Captions reach the screen when the original's do: its text layer uploads one field a frame, the
  caption last.
- The rider look keeps each rider's head point from its last contact, as the original does.
- R-0061's seven captures, the M4-16 primary's kept frames and the HUNTER tour's captures: 0
  differing pixels ([R-0063](research/R-0063-race-arrow-and-bg3-uploads.md)).

Updated 26 September 2026 (FRONT-END-ENDINGS): **a tour's gold medal plays its ending, and PICK
TOUR reveals the tours it opens, as the original does.**
- Each of the eight tours has its own scripted ending on a gold screen; then the menus come back.
- When the unlock rule's counts match, PICK TOUR first shows the tours as they were, slides, then
  shows the new ones.
- Against captures of the original from power-on (every tour's gold, reached with forced
  completions, and one run through 24 of the game's 25 completions), every frame matches: no state
  difference and every compared picture equal ([R-0062](research/R-0062-gold-endings.md)).
- Not yet: HUNTER's ending ([HUNTER-ENDING](../tasks/HUNTER-ENDING.md)) and a completion by a fifth
  win ([FIFTH-WIN-COMPLETION](../tasks/FIFTH-WIN-COMPLETION.md)).
- Pack profile **v22** adds the endings' content (`content pack --rules
  tests/manifests/content/classic-crawler-tracks-pack.json --out
  local/classic-pal-crawler-tracks-v22.pack`).

Updated 26 September 2026 (RACE-RIDERS-OPPONENTS): **every rider races, against every opponent
the one-player menus choose.**
- The rider changes no physics. It chooses its voices, its tutorial hints (the records keep which
  riders' hints have ended), its sprite colours and the HUD's ink colour.
- The opponent sets the computer's skill: SILVIA (after a bronze) and GOLDWYN (after a silver)
  catch up faster and launch their tricks by their own rules.
- Against seven captures of the original's races every update matches. Their pictures match apart
  from the off-screen rider arrow, which native has never drawn, and two residues of a frame or two
  on one track ([RACE-OFFSCREEN-ARROW](../tasks/RACE-OFFSCREEN-ARROW.md)). The menus around ANDREW's, SILVIA's
  and GOLDWYN's races match on every frame: 7,957 pictures and the records
  ([R-0061](research/R-0061-riders-and-opponents.md)).
- The caption's blank now reaches the screen a picture later, as in the original.
- Pack profile **v21** adds two tables (`content pack --rules
  tests/manifests/content/classic-crawler-tracks-pack.json --out
  local/classic-pal-crawler-tracks-v21.pack`).

Updated 26 September 2026 (RACE-PAUSE-EXITS): **the race's pause menu ends a one-player race as
the original does.**
- In a race started from the menus, its second choice (the original's QUIT) goes back to NOW
  PLAYING during the start countdown, and after it shows the result with QUIT and counts a loss.
- Leaving a result where no record was placed is a frame shorter, as in the original.
- Against three captures of the original (a quit, a restart and a lap race's quit), every frame
  matches: 529 pictures, the menus' state and the records ([R-0060](research/R-0060-pause-exits.md)).

Updated 26 September 2026 (FRONT-END-TOUR-END): **a tour's completion shows the medal award,
as the original does.**
- The medal falls onto the rider on a podium until a press, then the menus come back, the unlock
  rule runs, and PICK TOUR returns with the new medal; its choice, or Y, goes on to PICK TRACK.
- A completion comes from a tour's fifth win, or at once when pad 1 holds exactly Select + X + R
  as the result is left (the original's forced completion).
- Against captures of the original (a bronze and a silver award, and PICK TOUR's exits), every
  frame matches: 0 differing pixels in 4,161 pictures, and equal menu state, OAM buffer
  and text map ([R-0059](research/R-0059-tour-completion.md)). The SNES screen now draws mode 2.
- Not yet: the gold medal's endings and the reveal of newly opened tours
  ([FRONT-END-ENDINGS](../tasks/FRONT-END-ENDINGS.md)).
- Pack profile **v20** adds the award's content (`content pack --rules
  tests/manifests/content/classic-crawler-tracks-pack.json --out
  local/classic-pal-crawler-tracks-v20.pack`).

Updated 26 September 2026 (FRONT-END-LAP-RESULT): **after a lap race too, 1P goes on as the
original does.**
- A lap race's result is the menus' graph of every lap: twenty dots fly to their laps' times,
  beside each rider's total and best lap and the track's record line. A press on pad 1 leaves it.
- The best laps become the personal bests and the track's records, as the original's cartridge
  RAM has them. So every race the app starts (MIKE against BRONSEN, not the stunt event) now
  comes back to PICK TRACK.
- Known difference: the race's pause menu restarts inside the race and has no quit, where the
  original goes back to NOW PLAYING or scores the quit ([RACE-PAUSE-EXITS](../tasks/RACE-PAUSE-EXITS.md)).
- Against three captures of the original (a won and a lost ZOOM ZOO, and a second race with a
  record), every frame matches from each race's return to the end: 0 differing pixels in 4,104
  pictures, and equal menu state, OAM buffer and text map ([R-0058](research/R-0058-lap-result.md)).
- Pack profile **v19** adds the lap result's text (`content pack --rules
  tests/manifests/content/classic-crawler-tracks-pack.json --out
  local/classic-pal-crawler-tracks-v19.pack`).
- Next: the tour's end ([FRONT-END-TOUR-END](../tasks/FRONT-END-TOUR-END.md)).

Updated 26 September 2026 (FRONT-END-1P-CONTINUATION): **after a one-run race, 1P goes on as
the original does.**
- The menus take over on the frame the native race's result load begins: the menus' reload, the
  result screen with the track's records, the waits for a release and a press, then PICK TRACK
  again on the next track after a win.
- The statistics, the top three records, the personal bests, the done tracks and the loss flag
  are updated as the original's cartridge RAM has them. There is no game over in the original.
- Against a won and a lost DRAGSTER, every frame matches from the race's return to the next race:
  0 differing pixels in 2,577 pictures, equal menu state, OAM buffer and text map, and equal
  records ([R-0057](research/R-0057-one-run-result.md)).
- Pack profile **v18** adds the result's stream and icons (`content pack --rules
  tests/manifests/content/classic-crawler-tracks-pack.json --out
  local/classic-pal-crawler-tracks-v18.pack`).
- Next: the lap result ([FRONT-END-LAP-RESULT](../tasks/FRONT-END-LAP-RESULT.md)), then the
  tour's end ([FRONT-END-TOUR-END](../tasks/FRONT-END-TOUR-END.md)).

Updated 26 September 2026 (FRONT-END-1P-SETUP): **1P runs the original's four setup screens
to the race.**
- PICK YOUR UNI, PICK TOUR, PICK TRACK and NOW PLAYING slide in and out as in the original, with
  every back path, and NOW PLAYING's Race starts the chosen race.
- The race scenarios are MIKE's against BRONSEN. Another rider or a stunt event shows a notice.
- Against nine captures of the original, every frame matches: 0 differing pixels in 6,166
  pictures, and equal menu state, OAM buffer and text map. The captures cover moves, locked
  tours, the medal line, laps and stunt texts, and Exit.
- The SNES screen now applies colours written during the picture (the rider menu's HDMA palette
  split), and the text printer prints track names, numbers and objects
  ([R-0055](research/R-0055-rider-menu.md), [R-0056](research/R-0056-tour-track-now-playing.md)).
- Pack profile **v17** adds the four screens' content; live play needs it (`content pack --rules
  tests/manifests/content/classic-crawler-tracks-pack.json --out
  local/classic-pal-crawler-tracks-v17.pack`).
- Next: [FRONT-END-1P-CONTINUATION](../tasks/FRONT-END-1P-CONTINUATION.md). See
  [FRONT-END-1P-SETUP](../tasks/FRONT-END-1P-SETUP.md).

Updated 26 September 2026 (FRONT-END-MAIN-MENU): **the app starts at power-on, as the original
does.**
- It shows the Nintendo screen, the title and the main menu (1P, 2P, VS, LEAGUE, OPTIONS), with
  the arrow, its easing and the palette cycle. 1P starts DRAGSTER; the other choices and the idle
  demo show a notice and return to the menu.
- Against three captures of the original, every frame matches: 0 differing pixels, and equal
  menu state and OAM buffer.
- The front end's pieces serve every later screen: a general SNES screen renderer (as the
  reference emulator's PPU draws), the game's text printer, and a frame model of the boot
  ([R-0054](research/R-0054-boot-title-main-menu.md)). Pack profile **v15** adds the front
  end's content; live play needs it (`content pack --rules
  tests/manifests/content/classic-crawler-tracks-pack.json --out
  local/classic-pal-crawler-tracks-v15.pack`).
- Next: [FRONT-END-1P-SETUP](../tasks/FRONT-END-1P-SETUP.md). See
  [FRONT-END-MAIN-MENU](../tasks/FRONT-END-MAIN-MENU.md).

Updated 25 September 2026 (COVERAGE-ROADMAP): **the path from the race engine to the whole game
is mapped and queued.**
- All game code runs in banks `$80-$83`: 636 routines, 219 cited by native code, almost all in
  the race. The main loop runs the main menu, then a game mode: 1P, 2P, VS, LEAGUE, OPTIONS, or,
  after 480 idle frames, the demo (a split-screen race of two computer riders).
- New captures of each mode confirm the table. 136 routines (17,788 bytes) run in none of the
  captures yet.
- The queue makes the native app a complete one-player game first: the main menu, the 1P setup
  screens, the continuation after a race. Then the result icons, the split-screen race, the
  demo, 2P and VS, OPTIONS and LEAGUE, the stunt events, and audio (after a decision).
- Next: [FRONT-END-MAIN-MENU](../tasks/FRONT-END-MAIN-MENU.md). See
  [COVERAGE-ROADMAP](../tasks/COVERAGE-ROADMAP.md).

Updated 25 September 2026 (RESULT-TITLE-GLYPHS): **DOWN+UP and BOO! start in the app, and every
result title follows the original's text printer.**
- The original prints the title through its general text printer. Letters and digits get the
  big font. Any other byte of a track's name gets a small glyph one tile wide: `+`, `!`, `'`,
  and `_` as the small space ([R-0053](research/R-0053-result-title-printer.md)).
- The titles of both tracks match the original's shapes on every captured result frame, and
  match to the pixel on frames in native's palette phase.
- A winner's result now also draws while the opponent is still riding, as the original does.
- The user's stated goal (25 September 2026) is the whole game natively, menus and all. Next is
  a coverage roadmap that inventories the systems not yet recovered and queues their tasks. See
  [RESULT-TITLE-GLYPHS](../tasks/RESULT-TITLE-GLYPHS.md).

Updated 25 September 2026 (NATIVE-READABILITY part 3, task accepted): **no function in
`src/core` exceeds 80 lines, and the presentation reads by concern.**
- `presentation.cpp` is split into the SNES picture's parts, the result screen, the legacy
  DRAGSTER picture, the window and palette timeline, and the HUD. The split is a verified pure
  move of 114 units. `render_classic_race` reads as the picture's layers in order.
- The HUD's text queue, the result map, the rider look and the three runners' `main` are small
  named steps.
- Every address the code cites resolves to a function, member or constant.
- Pictures and behaviour are unchanged: see the task record for the gates, the equivalence
  sweep's pictures, 1,592 HUNTER frames and 243 legacy DRAGSTER frames.
- Next: [RESULT-TITLE-GLYPHS](../tasks/RESULT-TITLE-GLYPHS.md). See
  [NATIVE-READABILITY](../tasks/NATIVE-READABILITY.md).

Updated 25 September 2026 (NATIVE-READABILITY part 2): **the race engine reads by game system,
and no simulation function exceeds 80 lines.**
- `movement.cpp` is split into one file per system, as a verified pure move: 82 of 82 functions
  are unchanged. The systems are the race update, rider motion and pose, the AI, the
  announcements, the X trick, the special tiles, the HUNTER effects, progress, camera, setup
  and state IO.
- Each system was then rewritten as small named steps with named constants. The reward queue
  the user flagged now states its `$81:C238` quirk once (`takes_reward_path`), and the
  announcement events are named by their captions.
- Behaviour is unchanged:
  - every gate passes;
  - the native equivalence sweep is identical over 1.9 million updates, 1,047 restarts from
    saved states and 2,052 pictures;
  - 3,000 damaged states get the same result and refusal on both sides;
  - the 48 HUNTER captures are unchanged.
- All 351 ROM addresses the code cites have a record, and no citation was lost. Part 3
  (presentation and runners, tier 2) is next. See [NATIVE-READABILITY](../tasks/NATIVE-READABILITY.md).

Updated 25 September 2026 (NATIVE-READABILITY part 1): **the recovered C++ now has measurable
style rules, one format, and an index from every cited original address to the native code.**
- `src/core/README.md` "How this code is written": nine rules (game-meaning names, named
  constants, functions of at most 80 lines, intent-first comments with one evidence line, `$`
  only for addresses, ROM quirks in named helpers, guards through one helper, the index, the
  format). The reviewer checklist checks them.
- `src/core` is formatted with `src/core/.clang-format`. The lab-release object code is
  identical, and every gate, 1.23 million updates of native-against-native equivalence and
  both recompare sweeps are unchanged.
- `coverage native-symbols --lookup '$81:C238'` names the native function citing an address,
  with its records. The static map names native symbols beside 216 of its 636 routines.
- 22 functions still exceed 80 lines. Next is part 2 (tier 1): the simulation, starting with
  the reward queue. See [NATIVE-READABILITY](../tasks/NATIVE-READABILITY.md).

Updated 25 September 2026 (NATIVE-READABILITY recorded): **next is a readability pass on the
recovered native code, at the user's request, before RESULT-TITLE-GLYPHS.**
- The user asked whether the reward-queue update in `src/core/movement.cpp` is readable. It is
  not: it reads as an annotated translation of `$81:C238`. D-0003's readability rule was never
  measured, and 15 `src/core` functions exceed 80 lines at `47708b4`.
- [NATIVE-READABILITY](../tasks/NATIVE-READABILITY.md) refactors the recovered code under the
  frozen gates with no behaviour or format change, and adds an address-to-native-symbol index
  so reverse engineering stays a lookup ([D-0003 update](decisions/D-0003-human-readable-native-code.md)).
- A game-systems architecture stays deferred until recovery reaches beyond the race engine.

Updated 25 September 2026 (HUNTER-EFFECTS): **all 36 race tracks now match the original over
their whole compared windows on the sweep captures** (one review input on TWO LOOPS still differs:
[ROLLING-CONTACT](../tasks/ROLLING-CONTACT.md)).
- The HUNTER tour's tag effects are native ([R-0052](research/R-0052-hunter-effects.md)): when
  the hunter touches the player, one of eight timed effects starts, announced at the front of
  the queue.
  - The effects are barf mode, hedgehog speed, power bounce, screen flip, invisible track,
    slow motion, wobble mode and control reversed.
  - Effects 1 and 5 skip whole race updates; effect 2 changes the player's landings; effect 7
    reverses the controls.
  - The others change the picture. All eight are drawn, matching the original's pictures to
    the pixel apart from the declared off-screen arrow.
- The HUNTER opponent is character 20: its own palette and voices.
- Other tracks' states are now `URTRnn06` (916 bytes), and pack profile **v14** adds the effects'
  blink table and the opponent palette. Live play needs pack v14 (`content pack --rules
  tests/manifests/content/classic-crawler-tracks-pack.json --out
  local/classic-pal-crawler-tracks-v14.pack`, then rebuild app-debug).
- Next: [NATIVE-READABILITY](../tasks/NATIVE-READABILITY.md) (user request, entry above), then
  [RESULT-TITLE-GLYPHS](../tasks/RESULT-TITLE-GLYPHS.md) (DOWN+UP and BOO! cannot start in
  the app), then the stunt events.

Updated 25 September 2026 (TILE-PAIRS-8-12-26): **35 of the 36 race tracks now match the
original over their whole compared windows.**
- Native now reproduces the loop (tile flag pair 26), in movement and at the loop's top in
  contact, plus pairs 8, 12 and 28 ([R-0051](research/R-0051-loop-and-tile-pairs.md)).
- LAST ONE, JUMPOVER, DOWN+UP and HIGHROAD, which stopped, match to the end, released and
  with Right held. On DOWN+UP the player rides the loop.
- The loop's words and pair 8's counter are new state, so other tracks' states are now
  `URTRnn05` (854 bytes). No frozen gate moved.
- The one difference left is TWO LOOPS from update 1,252. It is the HUNTER tour's tag effects
  (`$83:CEC9`): when the riders touch, one of eight timed effects starts with its own
  announcement. Next: [HUNTER-EFFECTS](../tasks/HUNTER-EFFECTS.md). Pair 4 stays guarded
  (never reached).

**Live play needs pack v13** (`classic.pal.crawler.tracks.v13`: v12 plus the loop's x steps).
Build it with `content pack --rules tests/manifests/content/classic-crawler-tracks-pack.json
--out local/classic-pal-crawler-tracks-v13.pack`, then rebuild app-debug.

Updated 24 September 2026 (LOCKED-TOURS): **all 45 tracks are now reachable in the laboratory,
and 15 of the 20 locked race tracks match the original.**
- The five locked tours (JUMPER, BOUNDER, RUNNER, SPRINTER, HUNTER) open with a preloaded
  cartridge RAM (`track_reference capture --unlock-tours`; the product never runs original
  code).
- Pack profile **v12** carries their tracks, and each has a native scenario.
- The HUNTER tour runs at AI level 3. Every tour's opponent can turn around on steep slopes
  (`$0C73`), which is new state: other tracks' states are `URTRnn04`.
- Four locked tracks stop at tile pairs 8, 12 or 26, and TWO LOOPS differs at update 1,252
  ([R-0050](research/R-0050-locked-tours.md)).

Live play needs pack v12 (`content pack --rules tests/manifests/content/classic-crawler-tracks-pack.json
--out local/classic-pal-crawler-tracks-v12.pack`, then rebuild app-debug).

Updated 24 September 2026 (RACE-FINISH-BREADTH): **new tracks' finishes and one-run results
match the original.** The finish slowdown skips every third update by a counter that starts
at race setup (`$0304`), not by the absolute frame. Native used the frame, and so was wrong
after the first finish on 9 of the 14 new tracks. Captures on boundaries 0, 1 and 2 (mod 3)
are now exact through both finishes. WARIO PAINT and DRAGRACE (lost), FLAT FUN (won) and the
lap race MEGAJUMP (lost) are exact through the result load to the stable result
([R-0049](research/R-0049-race-finish-breadth.md)). Next: [LOCKED-TOURS](../tasks/LOCKED-TOURS.md), the
25 tracks in the five tours a cold start does not offer.

Updated 24 September 2026 (RACE-GUARDS): **no cold-start race stops at a native guard any
more.** All 16 race tracks match the original over their compared windows. Longer captures
to frame 4,400 of INFINITY, HAIRPIN HILL, MONSTER and HYBRID, released and with Right held,
match to their ends or to a finish. Every track runs 4,000 held-input updates clean in the
app ([R-0048](research/R-0048-race-guards.md)). Two recoveries did it:
- The checkpoint-seen flags are 80 bytes, not 20, so five- and seven-lap races index past the
  twentieth. Other tracks' states are now `URTRnn03` (836 bytes); DRAGSTER and ZOOM ZOO are
  unchanged.
- An inverted AI marker leaves the opponent with every input released and its direction
  neutral, as the port-2 reader sets it before the AI runs.

Next: [RACE-FINISH-BREADTH](../tasks/RACE-FINISH-BREADTH.md). No new track's finish or result
load is compared yet.

Updated 24 September 2026 (SPECIAL-TILE-RESPONSE): **the special tiles no longer stop any
captured race.** The original dispatches a rider's selected tile by flag pair in vertical
contact and again in movement; native now reproduces the lift (flag 25), mud (14), the
corkscrew (10) and the jump-driven tile (16), with every routine their state reaches
([R-0047](research/R-0047-special-tiles.md)). With the release capture:
- SWITCHER, MEGAJUMP, DRAGRACE, PINGPONG and SHORT CUT are exact over their whole windows;
  **13 of the 16 compared races now match the original to the end**.
- CROCK and WARIO PAINT are exact over 3,004 and 3,011 updates.
- Held-input captures put the player on mud and through a whole corkscrew, and match.
- The corkscrew raises the rider's sprite priority: 16 pictures through it match to the pixel.

Other tracks' states are now `URTRnn02` (776 bytes). DRAGSTER and ZOOM ZOO keep their
742-byte layouts, and take the same 776-byte extension (`URDG0002`, `URZZ000C`) only while a
special-tile word is live; no frozen gate moved. **Live play needs pack v11**
(`classic.pal.crawler.tracks.v11`: v10 plus the corkscrew heights). Rebuild it with `content
pack --rules tests/manifests/content/classic-crawler-tracks-pack.json --out
local/classic-pal-crawler-tracks-v11.pack`, then rebuild `app-debug`. Still stopping: MONSTER
and HYBRID at `inverted AI marker is unrecovered`, INFINITY and HAIRPIN HILL at `race checkpoint
index invalid`. Both are [RACE-GUARDS](../tasks/RACE-GUARDS.md), ready next. Tile flag pairs 4,
8, 12, 26 and 28 stay guarded.

Updated 23 September 2026 (TRACK-BREADTH accepted): **TRACK-BREADTH is accepted for the 20
tracks a cold start reaches, and [SPECIAL-TILE-RESPONSE](../tasks/SPECIAL-TILE-RESPONSE.md) is
ready.** After part 3, the user played EAST and LOOPER live and found two faults, both now
fixed:
- LOOPER's track picture did not wrap past the playfield's right edge (#13, R-0046
  observation 17).
- One-run tracks' result screens showed DRAGSTER's name (#14, observation 18). EAST's and FLAT
  FUN's results now match the original's title exactly.

The follow-ups, each its own task, are listed in TRACK-BREADTH's handoff. Weekly usage was 96%
when this was written; the next session starts after the reset on 24 September 08:00Z unless the
user overrides again.

Updated 23 September 2026 (TRACK-BREADTH part 3): **all 16 race tracks a cold
start reaches now start natively, chosen by id** (`frontend run --track NN`), from
pack profile **v10** (`local/classic-pal-crawler-tracks-v10.pack`; a v9 pack is
refused, rebuild with `content pack --rules
tests/manifests/content/classic-crawler-tracks-pack.json`). Each uses its own race
mode, lap count and content from the ROM. LOOPER, FLAT FUN, HYBRID, WARIO PAINT, CROCK and EAST
match the original exactly over about 1,500 released-controller updates, as DRAGSTER
and ZOOM ZOO do; the sampler's playfield edges were recovered on the way. Their pictures
show ZOOM ZOO's residue on consecutive frames of the countdown and GO window (updates
190-300, after the review found and fixed a parity fault on odd-boundary tracks) and at
sampled race frames beyond. Native still stops at a guard on an unrecovered branch on
seven of the other eight (PINGPONG first diverges, at update 1,068), and some exact tracks
reach one later in a race: CROCK at update 1,731 and WARIO PAINT at 1,719 even with the
controller released, HYBRID at 2,053 (`inverted AI marker is unrecovered`). So a new track
can still abort in play; EAST and LOOPER ran 4,000 held-input updates without one. No
new-track finish or result is compared yet ([R-0046](research/R-0046-track-breadth-matrix.md) observations 12-16).

Updated 23 September 2026 (TRACK-BREADTH part 2): **the 20 tracks a cold start
reaches (tours CRAWLER, SHUFFLER, WALKER, HOPPER) are captured through the
original menu and compared with native; four new tracks match exactly** (FLAT
FUN, WARIO PAINT, CROCK, EAST) over about 1,500 updates with the controller
released, beside DRAGSTER and ZOOM ZOO. Seven more match until a native guard on
an unrecovered branch, PINGPONG diverges in `opponent.response_b` after 1,068
updates, two differ only in their lap count (5 and 7), and four are stunt events,
a separate solo mode. The static playfield arms `$80`, `$20` and `$10` are now
observed. See [R-0046](research/R-0046-track-breadth-matrix.md); the task stays in
progress with native selection by track id next.

Updated 23 September 2026 (TRACK-BREADTH part 1): **every track in the ROM is
located and unpacked, and each is started natively; the per-track matrix is in
[R-0046](research/R-0046-track-breadth-matrix.md).** Track *i* is asset `$C2 +
i` in the loader's directory at `$82:B332`; all 45 streams decode, and
`content rnc-inventory` writes the tracked manifest
`tests/manifests/content/track-streams.json`. A general tile producer
reproduces both accepted tracks' per-track pack entries byte for byte, and
`track_geometry` takes four more playfield shapes read from the listing. With
the controller released for 1,200 updates, 16 tracks complete, 28 stop on one of
two named unrecovered branches and one (LITTLE DIPPER) is refused for its
shape. No new track is
compared with the original yet. The task stays in progress
([TRACK-BREADTH](../tasks/TRACK-BREADTH.md)); part 1 was merged as a checkpoint
because the session started at 90% weekly usage on the user's override.

Updated 23 September 2026 (PR-WORKFLOW): **changes now reach `main` only
through pull requests.** Hosted CI runs on pull requests, `main` requires its
checks on an up-to-date branch and accepts merge commits only, and pull request
descriptions follow `.github/pull_request_template.md`. See
[PR-WORKFLOW](../tasks/PR-WORKFLOW.md) and the source-control section of
[the workflow](AGENT_WORKFLOW.md#source-control-and-integration).

Updated 23 September 2026 (integration): **STATIC-CODE-MAP is reviewed and
integrated** (tier 2, approved with should-fix items, all applied; claimed on
the user's explicit override of the reset boundary at 89% weekly usage).
`python3 tools/project.py coverage disassemble` writes an ignored listing of
banks `$80`-`$83`, and `coverage static-map` writes the tracked
[docs/map/static/](map/static/code-banks.md). Every recorded site decodes at
its recorded length, and every byte has one class: 41,778 observed, 36,321
inferred, 92 data, **52,881 unknown (40.4%)**
([R-0045](research/R-0045-static-code-map.md)). That is above D-0008's
one-quarter trigger, so no more heuristics were added; the unknown regions
are targets for dynamic capture. Reproducing the tracked files needs the four
raw coverage captures behind the tracked maps, not only the ROM. Next:
[TRACK-BREADTH](../tasks/TRACK-BREADTH.md), now ready, after the weekly reset on
24 September 08:00Z or on a user override. Acceptance is conditional on the
final-tip CI in `artifacts/static-code-map-integration/closeout.json` in the
main checkout.

Updated 22 September 2026 (integration): **CLASSIC-SPLIT-TIME is reviewed
and integrated**; acceptance is conditional on the final-tip CI and remote
verification recorded in the ignored closeout
`artifacts/classic-split-time-integration/closeout.json` in the main checkout.
The two centred HUD fields are now drawn as the original draws them all race
long, not only at the finish ([R-0044](research/R-0044-classic-split-time.md)):
each rider's crossing time after a lap and at the finish, and at a checkpoint
the other rider has already passed the signed split against the first rider
through, `+M:SS:t` for the player and, by the original's own constant, always
`-` for the opponent; the first rider through a slot draws nothing, and the
cells blank 118 updates after each crossing unless the rider has finished. The
request is made after the lap routine and before the clock ticks, so the split
reads the previous update's clock (509 of 509 splits across 77 captures' WRAM,
against 448 for the current one). Native's engine already kept everything but
the first rider's stored clock, which is presentation history in
`ClassicRaceHudClock`. Measured: **0 differing pixels in both centred bands on
every frame of every set** - the primary's 274 kept frames (whole picture
18,601 -> 2,374, the rest the off-screen arrow), the brake race's 274,
trick-long's 192, 79 plus 60 consecutive primary frames across every kind of
transition, the lap-change, crossing and finish consecutive sets, and 34
consecutive DRAGSTER frames across its checkpoint, blank and finish. No pack
or state change; review tier 2 under D-0008: approved at the first round, report `a7cfc6b` on tag `archive/review/classic-split-time`, five should-fix items applied at `e225bfd`, with the reviewer's own withheld consecutive recaptures on five more originals of both tracks at 0 in both bands. Found on the way:
this host's ASan runtime now hangs before `main` (macOS 27.0, Xcode 26.1.1),
so the two sanitizer presets are unavailable locally and the Linux CI job is
their evidence.

Updated 22 September 2026: **no task is active; CLASSIC-SPLIT-TIME is ready.**
The session that came to dispatch it (Claude Fable 5.1, same provider) sampled
weekly usage at 79% against D-0004's 80% reserve floor, one point short of the
rule's stop, and prepared the task record instead of starting it:
[CLASSIC-SPLIT-TIME](../tasks/CLASSIC-SPLIT-TIME.md) recovers the original's
signed split time, which occupies the two centred HUD cells during the race
(R-0043 measured `-0:00:1` and a signed `0:01:3`; native draws those cells only
at the finish). Claim it after the weekly reset on 24 September 08:00Z or on an
explicit user override. CLASSIC-RACE-HUD's acceptance conditions are verified in
its closeout (final-tip run 35517040155 green on both platforms, remote
matching), and its record now says so.

Updated 22 September 2026 (later): **CLASSIC-SPLIT-TIME is in progress in
`.worktrees/classic-split-time` (claimed about 10:45Z on the user's instruction,
its own session owns its row and closeout); after it, STATIC-CODE-MAP, then
TRACK-BREADTH, under [D-0008](decisions/D-0008-static-map-track-breadth-review-tiers.md).**
The user asked how much of the game is reconstructed and why progress is slow.
Measured against the ROM: the union of the four coverage maps executes 41,778
bytes, 2.0% of the ROM and 32% of the code banks `$80`-`$83`; the records cite
64% of that observed code; two tracks are playable out of **45 RNC streams**
found contiguous in banks `$98`-`$9F` (DRAGSTER first, ZOOM ZOO second). By
features it is on the order of an eighth of the game. The causes recorded in
D-0008 are dynamic-only discovery with no static disassembly, review cost that
does not scale with risk, and tasks scoped to the smallest gain. The user
rejected running original code inside the product for any screen (goal, legal
risk, modding) and adopted the other three remedies: a static annotated code map
of the code banks seeded by the dynamic maps ([STATIC-CODE-MAP](../tasks/STATIC-CODE-MAP.md),
tier 2, ready), a per-track matrix of the whole track set through the shared
engine ([TRACK-BREADTH](../tasks/TRACK-BREADTH.md), planned behind it), and
review tiers by risk (now in AGENTS.md and the workflow). Weekly usage was 84%
at 11:20Z, above the reserve, so this session prepared records only and did no
other work; claim STATIC-CODE-MAP when CLASSIC-SPLIT-TIME is integrated, after
the reset on 24 September 08:00Z or on an explicit user override.

Breadth lines (D-0008): **tracks matched against the original: 2 of 45
inventoried streams accepted by frozen gates; 8 of 45 exact over about 1,500
released-controller updates in the TRACK-BREADTH laboratory comparison, 16 of 45
selectable natively by id (part 3)** (20 of
45 reachable from a cold start and captured, 16 of them races; 45 of 45 decode
and derive their tile content). **Code banks by class (STATIC-CODE-MAP, R-0045): of
131,072 bytes, 41,778 observed, 36,321 inferred, 92 data, 52,881 unknown
(40.4%, above D-0008's one-quarter trigger; the unknown regions are
dynamic-capture targets).**

Updated 20 September 2026: **CLASSIC-RACE-HUD is reviewed and integrated**;
acceptance is conditional on the final-tip CI and remote verification recorded
in the ignored closeout `artifacts/classic-race-hud-integration/closeout.json`
in the main checkout. The shared renderer now draws the original's in-race HUD
instead of an authored bar: the left field (the lap count on a tour race, the
word `race` otherwise, `finish` once the player's laps run out), the corner
clock with the original's tenths, and the two centred finish times, all on the
caption's own BG3 layer, in the caption's font sheet and colour, composed under
the riders with the measured red add and under the channel-6 window members
([R-0043](research/R-0043-classic-race-hud.md)). **No pack change**: every
glyph was already in `presentation.classic.font.v1`, so the profile stays
`classic.pal.crawler.two-tracks.v9`.

Measured against the originals, the HUD rows and the rows the authored bar used
to cover differ by **0 pixels on every frame on which the original is drawing a
race**: 274 kept frames of the M4-16 primary, 274 of the loser race, 192 of
trick-long, the 24 frames of the 9:59.9 time-out hold, DRAGSTER's twelve kept
race frames, and six sets of consecutive frames covering every transition the
change recovers. DRAGSTER 1400-3453 and its whole finish transition are
pixel-identical over the whole picture. Against a build of the base commit the
primary's whole-picture mismatch falls from 938,565 pixels to 18,601, and what
remains is two declared omissions: the off-screen rider arrow, and the
original's **signed split time**, which occupies the two centred cells during
the race and is a separate unrecovered mechanism - this task draws those cells
only at the finish, where they match exactly.

The recovery took **five review rounds, four of them returned**, and the record
keeps why. The HUD itself was right from the first candidate; every return was
about the original's redraw queue, which writes at most one field per update
with the left field first. In order: three fields drawn one picture late
because the queue's update numbers were applied to the drawn state; the
opponent's crossing also holding the clock; DRAGSTER holding on no crossing at
all, because its `$053F` branch enters the clock handler without clearing
`$0D17`; and the finish sequence placed at fixed offsets, which reproduce the
queue only while nothing competes for it. Each was found by a case the evidence
then in hand could not see, and the fourth round confirmed the final rule from
the ROM rather than from the record. Native now follows the queue itself.
Review records: [CLASSIC-RACE-HUD-review](https://github.com/malmazuke/unirally-reconstruction/blob/archive/review/classic-race-hud/tasks/CLASSIC-RACE-HUD-review.md)
on tag `archive/review/classic-race-hud`, and its rounds 2 to 5 on tags
`archive/review/classic-race-hud-2` to `-5` ([round 5, the approval](https://github.com/malmazuke/unirally-reconstruction/blob/archive/review/classic-race-hud-5/tasks/CLASSIC-RACE-HUD-review5.md)).

Updated 20 September 2026: **CI-FAST-PATH is reviewed and integrated**;
acceptance is conditional on the final-tip CI and remote verification recorded
in the ignored closeout `artifacts/ci-fast-path-integration/closeout.json` in
the main checkout. The hosted `synthetic.yml` now classifies each push on a
full-history checkout with the base revision's copy of
`.github/scripts/classify_changes.py`: a push that changes only Markdown under
`docs/` or `tasks/`, root Markdown or `.env.example` (renames, symlinks and
`docs/map/` excluded), whose base commit has a successful completed run of the
workflow, skips every build and test step and finishes green in about 23 s;
everything else takes the full path, now about 3.3 min because the Python
tooling tests run once per job. Measured on the task's own pushes: four
fast-path runs of 23 to 26 s and two full runs of 3.3 to 3.6 min, against 3
to 5 min for every push before. Review: one returned round (three required
corrections: renames, data under `docs/`, and the green-tip claim after a
cancelled run, now a base-run gate) and a confirming re-review with residuals
applied; [CI-FAST-PATH-review](../tasks/CI-FAST-PATH-review.md). No task is
dispatched next.

Updated 20 September 2026: **JEV-JUDGMENT-HARNESS is reviewed and
integrated**; acceptance is conditional on the final-tip CI and remote
verification recorded in the ignored closeout
`artifacts/jev-judgment-harness-integration/closeout.json` in the main
checkout. It adds `python3 tools/project.py judge ping|ask|evidence-lint`: a
standard-library client for TypeSafe's Jev that records every call (request,
response, versioned model, usage, elapsed time, state hash) as an artifact,
with the rule in [D-0007](decisions/D-0007-advisory-jev-judgments.md) that
every answer-derived check is optional and never a gate, that only tracked
records and authored state are sent, and that the key stays in the ignored
`.env`. The synthetic CI has no key and is unchanged. The evidence-lint
sweep over all 46 research records (37 s, 237k input tokens) raised 31
optional flags, one of which reads a real inconsistency in R-0025's status
line; reading those record by record is follow-up work. Review: one returned
round (two required corrections, four should-fix) and a confirming re-review;
[JEV-JUDGMENT-HARNESS-review](../tasks/JEV-JUDGMENT-HARNESS-review.md). The
next task is [CI-FAST-PATH](../tasks/CI-FAST-PATH.md), chosen by the user:
a docs-only fast path that still yields a green run for a records-only tip,
and one Python tooling-test run per CI job.

Updated 17 September 2026: **M4-16 is reviewed and integrated**; acceptance is
conditional on the final-tip CI and remote verification recorded in the ignored
closeout `artifacts/m4-16-integration/closeout.json` in the main checkout
(moved there by REPO-LOCAL-STATE-CLEANUP). If that file is absent, recover the
integration commit with `git log --first-parent main -- tasks/M4-16.md` and its
run with `gh run list --workflow synthetic.yml --commit <commit>`. M4 as a
milestone is **not** accepted and no milestone tag is due. No M4-17.

M4-16 delivers playable native ZOOM ZOO in the desktop app: native
initialization from the authenticated pack through countdown, a three-lap race,
the original's 10:00 time limit, finish, result loading, the result screen and
Race Again, with keyboard and gamepad. Pack `classic.pal.crawler.two-tracks.v9`
(57 entries; v5-v8 are refused) is extracted from the user's ROM and reproduces
byte for byte;
serialized state is `URZZ000B` (742 bytes). Native play does not execute the
original CPU. The work moved from GPT Astra to Claude Opus 5 under
[D-0004](decisions/D-0004-model-and-usage-budget.md) when those credits ran out,
with fresh Opus 5 independent reviewers.

Evidence, on the reviewed implementation `75626f8` and the integration commit:
exact original agreement over the primary start-to-result gate (6,225 states,
757 fresh-process restores, full restart), six complete cases covering both
outcomes, an idle late-start case (801 restores), seven reward and eight trick
probes, the M4-15 race matrix and the M4-12-M4-14 and DRAGSTER historical
matrix; four-preset tests; bootstrap, pack-only, wrong-ROM and bad-pack gates;
denied-execution autonomy; live keyboard play (earlier candidates) and a live
gamepad playtest with rider art (0 pose fallbacks) through a completed race,
result and restart; and frozen visual scenes with rider art, HUD, fade and
the start-line palette cycle matching the original. Review record:
[M4-16-review](../tasks/M4-16-review.md); task record: [M4-16](../tasks/M4-16.md);
research: [R-0035](research/R-0035-zoom-zoo-playable-recovery.md),
[R-0036](research/R-0036-zoom-zoo-rider-objects.md).

DRAGSTER ordinary controls (found in live play on 18 September 2026 local
time: Left or B while riding aborted and Y was ignored): recovered on
`task/dragster-ordinary-controls`, reviewed (`f427098`) and integrated; its
acceptance is conditional on the final-tip CI and the user's live playtest.
DRAGSTER runs the shared race engine from native initialization with its own
track content ([R-0038](research/R-0038-dragster-ordinary-controls.md)); seven
frozen originals (win, loss, tie, reversal, pause, random input) match every
742-byte state with fresh-process restores, and randomized ordinary-input
fuzzing over complete races finds no abort. Shared-engine corrections found on
the way (countdown A/X release, charge latch, roll bounce drive, zero-step roll
completion, the hold/rotation restore bound) keep the ZOOM ZOO gates. The legacy
DRAGSTER path and its historical gates are unchanged; live play needs the
two-track pack. Live play by the user is still due.

DRAGSTER's 10:00 race limit: candidate on `task/dragster-clock-limit`, not yet
reviewed ([R-0039](research/R-0039-dragster-clock-limit.md)). The shared engine
already applied `$81:C73E-C75B` for DRAGSTER, and native equals one original
idle timeline on all 742 declared bytes for frames 1328-31881, including the
9:59.9 hold, both riders finishing at 31534 with the 60000 no-time total and
the start of result loading. What changed is the result screen: it refused to
draw a timed-out result and now writes `MIKE ... NO TIME`, as the original
does. Its result loading is two updates late behind the SPC700 reset handshake,
as ZOOM ZOO's time-out already was, so the case is a declared incomplete
inventory rather than an acceptance freeze.

Declared omissions: audio; the original's decorative objects and captions
(start arrow and ring, hints, on-screen stunt names, opponent finish time,
WINNER caption, off-screen arrows) except both tracks' countdown, GO and
winner windows, recovered in R-0040 and ZOOM-ZOO-WINDOW-EFFECTS, and except the
on-screen stunt names, which the user chose as the next task and
[CLASSIC-STUNT-NAMES](../tasks/CLASSIC-STUNT-NAMES.md) now owns; **the in-race
HUD and both finish times are no longer omitted** - CLASSIC-RACE-HUD draws them
from the original's own fields (R-0043), leaving the off-screen rider arrow and
the signed split time those cells hold during the race; the result pixel
style;
the two-update later result load after a time-out (audio handshake timing).
Other tracks, riders, modes, menus and multiplayer remain outside the product.

Follow-ups from M4-16 findings. [DRAGSTER-PALETTE-CYCLE](../tasks/DRAGSTER-PALETTE-CYCLE.md)
is reviewed and integrated (acceptance conditional on its final-tip CI, closeout
`artifacts/dragster-palette-cycle-integration/closeout.json` in the main
checkout): DRAGSTER's race runs the same NMI palette
cycle ([R-0037](research/R-0037-dragster-race-palette-cycle.md)), visible as colour
0 in the GO and winner windows, which now take the cycled colour 0 when the pack
carries the tables (the two-track pack), matching the original where their
shapes agree; DRAGSTER v1 packs keep the accepted colours.
[DRAGSTER-WINDOW-EFFECTS](../tasks/DRAGSTER-WINDOW-EFFECTS.md) then recovered
when those windows appear and what shape each frame uses
([R-0040](research/R-0040-dragster-window-effects.md)): the original picks one
of a 25-table channel-6 family at `$15:8000` every frame, the countdown driver
`$83:E59C` from `$11C5` and the winner driver `$83:EA19` cycling members 7-24
from the winning rider's finish, and the vblank setup `$80:868E-$80:8699`
publishes the previous frame's choice. Native now draws the countdown digits,
their transitions, the alternating GO letters and the cycling winner banner
with no rider pose-pair gate, and its member equals the original's own pointer
on all 1,922 frames from 1533 to 3454 of a captured race. The family enters the
two-track pack additively as `presentation.effect.classic.window-tables.v1`;
the profile was then `classic.pal.crawler.two-tracks.v8` with 56 entries and
DRAGSTER v1 packs keep the accepted pose-keyed placement, so the accepted v1
contracts and the historical matrix are unchanged. That work is reviewed and
integrated (acceptance conditional on its final-tip CI, closeout
`artifacts/dragster-window-integration/closeout.json` in the main
checkout). The opponent-won banner beyond its
120-update counter is recovered by CLASSIC-PRESENTATION-UNIFICATION below. See
[NEXT_SESSION](../tasks/NEXT_SESSION.md).

[CLASSIC-PRESENTATION-UNIFICATION](../tasks/CLASSIC-PRESENTATION-UNIFICATION.md)
is reviewed and integrated (implementation `f8645d7`, rebased onto `main` as `e59744e`; review `a7f26c4`);
acceptance conditional on the final-tip CI and remote verification recorded in
the ignored closeout `artifacts/unification-integration/closeout.json` in the
main checkout. Presentation now scales the way
the simulation does: one renderer (`render_classic_race`) draws both tracks
from the 742-byte shared race state with track content selected by track from
the pack; the DRAGSTER-only renderer, its held rider art, its approximate fade
and its narrowing call path are gone from live play, and the accepted M3 v1
renderer remains only behind the frozen v1 contracts. The frozen DRAGSTER
contract race turned out to be the continuous-Right replay, whose inputs are
on record, so the shared engine reaches all seven frozen frames within their
thresholds; against the release-3213 originals the rectangle mismatch on the
132 window-effects frames falls from 757,274 to 680,807; the ten M4-16 ZOOM
ZOO scenes are pixel-identical to before; hidden runs of both tracks report 0
rider-pose fallback frames. The opponent-won winner banner is recovered over
its full length (presentation history plus a finish-time derivation, equal to
the original's `$80:868E` pointer on 2,226 of 2,226 frames of the opponent-won
capture). The shared engine reads its eight track-independent tables under
the neutral `physics.*` names. The launcher selects packs by the profile
recorded inside them, never by file name or track, refuses a typed pack of
another profile with the remedy, and reports a stale build before launch; the
four launcher defects from the 18 September playtest are closed.

[DRAGSTER-WINDOW-PAUSE](../tasks/DRAGSTER-WINDOW-PAUSE.md), from the user's
first play on that build, is reviewed and integrated (approved at `1d37c6a`,
report `067dbfe`, after one returned review; the re-review's items applied on
top); acceptance conditional on the final-tip CI in the ignored closeout
`artifacts/window-pause-integration/closeout.json` in the main checkout. The
countdown and winner windows are now
followed update by update the way the original's drivers keep `$11FD`
(`ClassicWindowPointer`): a pause disables the window and freezes the
countdown and the banner, and each rider's finish arms its own banner driver
with a 360-update life, the earliest-armed live driver owning the pointer.
Measured against seven originals captured with the user's ROM (two pauses,
an odd-length pause, two one-frame-apart finishes, the three accepted races),
native equals the original's pointer on every frame. R-0040's 360-frame
bound and "only the winner's driver runs" are corrected there.

[REPO-LOCAL-STATE-CLEANUP](../tasks/REPO-LOCAL-STATE-CLEANUP.md) is done on
`task/repo-local-state-cleanup` (18 September 2026 UTC), reviewed and
integrated; acceptance conditional on its final-tip CI in the ignored closeout
`artifacts/repo-local-state-cleanup-integration/closeout.json` in the main
checkout. Local state now has one home per kind: every worktree's `artifacts/`
moved intact to `local/evidence/<worktree>/` in the main checkout (115 GB,
including the DRAGSTER originals and the M4-16, M4-15 and idle captures the
gates read), the seven closeouts that lived in worktrees moved to
`artifacts/<task>-integration/` beside the earlier ones, and every recorded
gate script was repointed. All 93 registered worktrees and one unregistered
clone were removed, and 105 local branches were deleted after a patch-id audit
(nine with commits not represented on `main`, all review reports, were on
`origin` first, eight of them newly pushed; the two review reports the records cite but `main` lacked,
CLASSIC-PRESENTATION-UNIFICATION's and DRAGSTER-WINDOW-PAUSE's, are now on
`main`). Deleted: verified duplicate captures (7.6 GB), the M4-15 reviewer's
uncited exploration captures (11 GB), build output, caches and run-report
scratch. The repository went from 146 GB to about 117 GB; the DRAGSTER and
M4-16 differential gates pass from the new location. AGENTS.md now carries the
retention rule so a closing task leaves nothing behind in its worktree.

[ZOOM-ZOO-WINDOW-EFFECTS](../tasks/ZOOM-ZOO-WINDOW-EFFECTS.md) (18-19
September 2026 UTC, `task/zoom-zoo-window-effects`) binds the channel-6
window family for ZOOM ZOO, so its countdown digits, GO and winner banner now
draw from the original's own per-frame selection like DRAGSTER's. Read from
the existing M4-16 originals' WRAM, ZOOM ZOO's `$11FD` runs the same members
on the same drivers; the one difference is the countdown transition member,
`5 + $1229`, which race setup latches from the player's start reflection
(member 6 on DRAGSTER, 5 on ZOOM ZOO; derived from the track header). Two
shared corrections came with it: Start held after a pause resume keeps the
window off and the look still (the predicate now reads the engine's
suspended-update clock), and every window member composes after both riders
(the countdown members were drawn under them), which also fixes 75 DRAGSTER
frames where a rider sits under the digits or GO. Native's published
member equals the original's pointer on every frame of seven ZOOM ZOO
originals and the four DRAGSTER pause originals; every pixel the change
touches on the frames with original pictures matches the original. Reviewed
(one returned review, whose blocking finding corrected the compose rule, then
approval at `3e2d30d`, report `255a2c0`) and integrated by fast-forward;
acceptance conditional on the final-tip CI in the ignored closeout
`artifacts/zoom-zoo-window-integration/closeout.json` in the main checkout.

[ZOOM-ZOO-OPPOSING-INPUT](../tasks/ZOOM-ZOO-OPPOSING-INPUT.md) (19 September
2026 UTC, `task/zoom-zoo-opposing-input`) closes the last open follow-up: what
both tracks do when a player asks for both directions of one axis. A SNES pad's
rocker cannot close both contacts and the controller port publishes
`left & !right` and `up & !down`, so on the original such a pair is not "both
directions" but no direction: over a bounded window its whole WRAM is
byte-identical to a released pad's, and `$0311`/`$0313`/`$0315`/`$0319` read
exactly neutral ([R-0041](research/R-0041-opposing-directions.md)). DRAGSTER
already dropped opposing pairs at its call sites; ZOOM ZOO passed them to the
engine and diverged from the first update of such a window, so a keyboard or an
analog stick could drive its race with an input no rocker pad can deliver. The
shared race engine now applies the rocker once, for both tracks, after the
historical recovered-domain guard, which still reads the requested buttons, so
the M4-12 to M4-15 continuation domain and the legacy `update_movement` path are
unchanged. Three ZOOM ZOO originals hold opposing directions over complete
races - Left+Right for a 1,000-update riding window, both axes together, and the
countdown plus the entire result screen including Race Again - and native
matches every 742-byte row and every restore (801, 781 and 757). Two of them
reproduce accepted contracts byte for byte although their delivered timelines
differ: the idle late-start case (`205d1705...`) and the M4-16 primary
(`b4a34af7...`). The accepted M4-16 and DRAGSTER gates keep their recorded restore
counts. Reviewed (approve, then confirm on re-review, no blocking finding in
either round) and integrated by fast-forward; acceptance is conditional on the
final-tip CI and remote verification recorded in the ignored closeout
`artifacts/zoom-zoo-opposing-integration/closeout.json` in the main checkout.
What this game's own branches would do with both bits set stays
unrecovered: a standard rocker pad, through the audited core, cannot present it.
The accepted M3 `update_movement` path keeps the contradictory-direction
precedence recovered in `sample_controller` and is unchanged; the shared engine
never presents that precedence with a pair.

[CLASSIC-STUNT-NAMES](../tasks/CLASSIC-STUNT-NAMES.md) (19-20 September 2026)
draws the original's on-screen captions: the stunt names, the hint sentences and
the winner, draw and loser lines. They are the on-screen half of the reward
queue the engine already runs
([R-0042](research/R-0042-stunt-name-captions.md)): the event under the player's
read cursor indexes sixteen ASCII bytes in the table at `$17:C9F4`, each
character draws as two 8x16 font tiles `$10` apart on BG3 at word `$1800`, and
the queue blanks the caption two ways - a sentence ends by publishing sixteen
spaces, and `$81:BEA8-BEF1` blanks the display when the queue runs dry. The
renderer needs no new state; the pack gains one additive entry, the caption
table, under profile `classic.pal.crawler.two-tracks.v9`, and the font sheet was
already in it. The caption composes over the track, under the channel-6 window
members, and under the riders, where a sprite over a glyph shows
`red = min(31, sprite_red + 13)` - the caption's own attribute colour added
rather than either layer replacing the other. Every caption band measured
matches the original exactly: 274 kept frames of the M4-16 primary at worst
mismatch 0, the DRAGSTER and ZOOM ZOO frames, and eight frames naming a landed
`roll` and `twist`. Approved after three returned rounds, which caught a compose
order the primary had explained away as a declared omission, a throw on three
voice entries that would have ended a race, and an unsound gate shortcut the
primary had added; acceptance is conditional on the final-tip CI and remote
verification in the ignored closeout
`artifacts/classic-stunt-names-integration/closeout.json` in the main checkout.
Declared limits: no capture displays a voice entry (72-87), every measured blend
is on ZOOM ZOO, and the configuration selecting between the caption's two colour
indices is unrecovered.

## Accepted product and evidence

- Milestones M0–M3 are accepted; `m3` remains the latest milestone tag. The
  playable product is the identified PAL one-player CRAWLER/DRAGSTER slice
  through stable winner/loser results. Native play does not execute the original
  CPU. [M3 acceptance](research/R-0017-m3-acceptance.md) and
  [M4-01](../tasks/M4-01.md) define presentation limits.
- Exact user-ROM extraction produces the local 25-entry Classic pack. Audio,
  full rider art, other playable tracks/modes/riders, menus/progression and
  multiplayer remain outside the product. ROM/content/captures remain ignored.
- PAL ROM SHA-256 is
  `a1105819d48c04d680c8292bbfa9abbce05224f1bc231afd66af43b7e0a1fd4e`;
  the private locator is `local/rom-location.txt`.
- M4-00 through M4-15 are individually accepted; **M4 is not accepted**.
  M4-12 added autonomous native ZOOM ZOO continuation for both riders from
  end-1649 through 1849: 200 updates, exact 395-byte state, Right/neutral input,
  one seed and authenticated static content. [R-0030](research/R-0030-zoom-zoo-native-trial.md).
- M4-13 adds B jump, actual player support loss, landing and recovery in the
  same horizon. Primary B1681–1695 lands at 1745 and matches 104 subsequent
  updates. Two fresh independent cases and two corrected regressions match all
  bytes and restore before/after each full player landing. Captured dynamic
  native inputs remaining: zero. This is still not full-track support and has
  no production ZOOM ZOO frontend/presentation dispatch.
- Fresh Sol/medium [review](../tasks/M4-13-review.md) approved corrected code
  `13f80ff` after two findings in one correction round. App-debug and app-sanitize
  each passed 400 checks with no skips; all M4-12, DRAGSTER, content/replay and
  presentation gates passed. The merged build repeated primary and independent
  cases/restores. Hosted integration CI `34757217687` passed both platforms.
  Hosted Linux is synthetic coverage, not private Linux differential execution.

## M4-14 capability and integration

[R-0033](research/R-0033-sustained-traversal.md) records native continuous Right
from authentic end-1649 through 3299: 1,650 updates / 33 PAL seconds, both riders,
423-byte state (`URZZ0002`), no captured dynamic inputs or original CPU fallback.
Recovery at 2185 leaves 1,114 updates. This is local resumed progress followed
by continued traversal; the rider revisits the same section. It does not prove
monotonic advance, obstacle clearance or full-race completion.

Recovered behavior includes inverted/horizontal probes, steep contact and
landing, tile-selected mode/angle lifecycle, pose/control consumers, and leading
landing reward bookkeeping. The seven additive words per rider preserve old
395-byte `URZZ0001` expectations. Full reference hashes, static inputs and guard
identities are frozen; corrected continuous instruction audit authenticates
30,355,912 instructions and closes the reached future-state inventory.

Fresh Sol/medium [review](../tasks/M4-14-review.md) approved corrected candidate
`e730aaa`. Review found an extra conversion on a full 28-unit landing, missing
binary restore validation and an unclosed audit record. All are resolved; the
failed case remains a regression and a fresh untuned replacement passes 96
restores. A separate material late variation also passes. Primary and cases
retain the complete horizon and frozen recovery requirement.

App-debug and app-sanitize each passed 403 checks, no skips; all accepted
M4-12/M4-13 differential cases/restores and DRAGSTER/content/replay/presentation
gates pass. Denied-ROM/repository execution and negative controls establish the
bounded native runtime's autonomy. M4 remains incomplete; ZOOM ZOO frontend,
presentation/audio, full-track support and private Linux differential execution
are not claimed.

Primary Astra/medium started 13:09 UTC, shared weekly usage 26%; independent
approval around 13:54, usage 35%. These are account-wide observations, not a
controlled model comparison. No reset, purchase or provider switch occurred.
The [task](../tasks/M4-14.md) records the 45-minute reassessment and integration
commands. Final accepted integration is `38c72e8`, 55.61 minutes, shared usage 26% to 37%,
with green exact-tip CI and synchronized private main, recorded in the ignored closeout.
If absent, inspect `38c72e8` in git and `gh run view 34761303975`. Do not create
a second documentation-only CI cycle to transcribe that result.

M4-13 remains accepted at `b288396`; its final closeout took 42.81 minutes and
eight shared usage points (15% to 23%). Historical evidence remains in R-0032
and its task/review. For any future task, retain D-0004/D-0006 budget and automatic
review practices; M4-16 has its own exception and preparation; no M4-17 dispatch is authorized.

## Where to look

- [Task registry](../tasks/README.md), [M4-14](../tasks/M4-14.md) and
  [R-0033](research/R-0033-sustained-traversal.md): actual commits, commands,
  resources, review and next reference experiment.
- [Build and validation](BUILD_AND_VALIDATION.md): implemented CLI and private
  fixture boundaries; [native source guide](../src/core/README.md): source map.
- [Project plan](PROJECT_PLAN.md): longer-term M4–M6 scope; M5/M6 have not started.
- [Workflow](AGENT_WORKFLOW.md): ownership, review and required private-origin sync.

## M4-15 race completion

[R-0034](research/R-0034-zoom-zoo-race-completion.md) and the
[review](../tasks/M4-15-review.md) describe complete native race simulation
from authentic end-1649 through 6724, preserving the original opponent.
Both riders finish (6484/6488); stored times are 9802/9810 centiseconds.
The primary, three corrected regressions and two fresh withheld variations
match every 565-byte state and fresh restores. Debug/sanitizer each pass 405
synthetic checks, and all 28 accepted M4-12–14 differential/restore runs plus
DRAGSTER/content/replay/presentation gates pass. Denied repository/ROM access
and negative controls pass. Exact merged validation and remote/CI passed for `8bc2e71`; closeout evidence is
in ignored `artifacts/m4-15-integration/closeout.json`. Final time was 95.14 minutes,
shared weekly usage 38% to 55%; no reset or purchase. Recover missing evidence
with git and `gh run view 34785933369`.

Recovered coupled behavior includes direction control, checkpoint/lap/time
publication, camera visibility feedback, finish collision poses and continuation.
Review corrected throttle and jump early returns and malformed restore checks.
The finite first-finish announcement-queue invariant is authenticated before
native case evaluation; arbitrary player-queue restores are not covered.
No native race-start initialization, ZOOM ZOO frontend, rendering/audio,
subsequent result-screen loading or universal input coverage is claimed.
Hosted Linux synthetic CI does not establish private Linux differential coverage.
M4 remains incomplete and no milestone tag is due.
