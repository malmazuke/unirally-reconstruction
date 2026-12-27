# APP-SPLIT-RACE-REDRAW - The app stops when a two-view race starts on most tracks

## Assignment

- Status: **ready**. Queued 27 December 2026 by [SAVE-IMAGE-REMAINDER-3](SAVE-IMAGE-REMAINDER-3.md)
  ([R-0120](../docs/research/R-0120-first-race-start.md)).
- Milestone: M4. Review tier: **1** (the app's race loop, a serialized layout or both).

A 2P or VS race on a race track other than DRAGSTER and ZOOM ZOO ends the app with "split race state
requires native ZOOM ZOO, local DRAGSTER, a two-pad stunt event or a split idle demo". Seen on tracks
4, 11 and 34 (corpus routes `c105`, `c-t11-lower-317`, `c-t34-lower-319`) on main `487c6437` and with
no laboratory output asked for, so a player meets it.

- **Cause.** The app serializes the race state around every redraw (`src/app/sdl_main.cpp`,
  `canonical_before`) to check that drawing changes nothing. `write_split_state`
  (`src/core/race_state_io.cpp`) has no layout for these tracks and refuses. `front_end_runner` plays
  the same races, because it serializes only for a timeline.
- **The work:** a layout for the state, or a check that needs none; the app then plays all of the
  corpus's two-view routes, and equals the runner on them (`app-parity/app_vs_runner.sh`).

Reproduce: `unirally --content-pack PACK --hidden --updates 2200 --front-end-inputs INPUTS
--native-title-menu-audio`, with a route's pads from `local/evidence/save-image-exact/routes.json`.

## Handoff

Not started.
