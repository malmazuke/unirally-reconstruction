#pragma once
// The front end from power-on to the choice of a mode (R-0054) and, for 1P, the setup screens
// to the race: PICK YOUR UNI (R-0055), PICK TOUR, PICK TRACK and NOW PLAYING (R-0056), frame by
// frame as the original shows them. The state mirrors the original's where it is observable (the
// arrow, the palette cycle, the menus' words, the OAM buffer, the text map) so it can be compared
// with captures.
#include "audio_cue.hpp"
#include "presentation.hpp"
#include "rider_object.hpp"
#include "snes_screen.hpp"
#include "text_printer.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace unirally {

class ClassicContentPack;

// Pack content of the front end (profiles v15 to v17).
struct FrontEndContent {
    std::array<std::span<const std::uint8_t>, 256> assets{}; // by asset id; empty if not packed
    std::span<const std::uint8_t> base_palette, character_table, main_menu_text, arrow_frames;
    std::span<const std::uint8_t> menu_arrow_columns, cycle_colours;
    // The rider menu: the riders' name records (16 bytes each), its title, the decoration
    // animator's tables and the uni pictures (the race riders' pose frames and tiles).
    std::span<const std::uint8_t> rider_names, rider_menu_title, decoration_frames;
    std::span<const std::uint8_t> two_player_first_title, two_player_second_title;
    std::span<const std::uint8_t> versus_first_title, versus_second_title;
    RiderObjectContent uni_pictures;
    // The tour menu (profile v17).
    std::span<const std::uint8_t> medal_tiles, tour_menu_text, tour_badge_places, tour_levels;
    std::span<const std::uint8_t> tour_arrow_targets, tour_badge_pictures, medal_places;
    std::span<const std::uint8_t> medal_attributes, tour_names;
    // PICK TRACK and NOW PLAYING (profile v17), and the race tracks' names.
    std::span<const std::uint8_t> track_menu_tiles, track_menu_layout, track_menu_text, medal_words;
    std::span<const std::uint8_t> marker_tiles, race_kind_words, now_playing_text, time_words;
    std::span<const std::uint8_t> laps, qualifying_scores, track_names;
    // The one-run result screen (profile v18): its text (`$80:D187`) and icons (`$80:D17B`).
    std::span<const std::uint8_t> result_text, result_icons;
    std::span<const std::uint8_t> result_fifth_row; // $80:D1DB, human opponent (R-0071)
    std::span<const std::uint8_t> local_continue_text, vs_champions_header, vs_champions_row,
        pick_challenger_title;
    // $80:C120: a VS tie's REMATCH (profile v38, R-0095).
    std::span<const std::uint8_t> vs_rematch_text;
    // OPTIONS and RECORDS' five original text streams and per-row arrow columns (R-0072).
    std::span<const std::uint8_t> options_menu_text, options_arrow_columns;
    std::span<const std::uint8_t> records_menu_text, records_arrow_columns;
    std::span<const std::uint8_t> rename_who_title, define_player_who_title;
    std::span<const std::uint8_t> define_player_warning, define_player_confirm_prompt;
    std::span<const std::uint8_t> rename_prompt, keyboard_text;
    // The cartridge RAM's defaults from `$83:8000` (its signature first) and the track kinds
    // the defaults read (SAVE-FILES).
    std::span<const std::uint8_t> cartridge_defaults, track_types;
    std::span<const std::uint8_t> league_slot_text, league_names, league_warning, league_title,
        league_minimum, league_maximum, league_prompt, league_table_text, league_awards_text,
        league_continue_text;
    std::span<const std::uint8_t> track_records_text, track_records_objects, high_scores_text,
        player_scores_text, player_scores_values, group_scores_text, group_scores_empty;
    // The lap result (profile v19): the headings and graph, the record line, the two rows.
    std::span<const std::uint8_t> lap_result_text, lap_result_record, lap_result_player,
        lap_result_opponent;
    // The medal award (profile v20): its tables at `$83:B120` and the medal's second art.
    std::span<const std::uint8_t> award_tables, award_medal_art;
    // Each tour's ending tables (profile v22), by tour (`$00D0`): CRAWLER, JUMPER, SHUFFLER,
    // BOUNDER, WALKER, RUNNER, HOPPER, SPRINTER.
    std::array<std::span<const std::uint8_t>, 8> ending_tables{};
    // HUNTER's ending (profile v23): the pages' HDMA tables, `$80:E37B` (INIDISP) and `$80:E3A1`
    // (BG1VOFS), and the credits' text (`$83:AE01`), pose words (`$83:AE12`) and first 33
    // objects (`$83:AE72`).
    std::span<const std::uint8_t> reveal_brightness, reveal_offsets, credits_text, credits_poses,
        credits_objects;
    // The stunt result (profile v25): its nine text streams (`$80:F2EA-F4B4`) and the tally's five
    // cells (`$80:F7E7-F7FA`); its head colours are assets 0x26 + rider.
    std::span<const std::uint8_t> stunt_result_text, stunt_tally_cells;
    // The WIPE RAM menu (profile v36): its two streams, WIPE RAM then MAIN MENU (`$80:A9FE`),
    // its arrow columns (`$80:AA19`), and the warning, "initialising battery ram" and "nothing
    // done" (`$80:AAF9-ABC7`). Empty in an older pack, where the code is refused.
    std::span<const std::uint8_t> wipe_ram_menu_text, wipe_ram_arrow_columns, wipe_ram_messages;
    // The rider-name cheats (profile v37, R-0094): the names each race's setup tests and the name
    // it writes (`$83:FB56-FB89`); the credits picture is assets 0xBF (tiles), 0xC0 (map) and 0xC1
    // (colours). Empty in an older pack, where no name is a cheat.
    std::span<const std::uint8_t> name_cheats;
    // The keyboard's name check (profile v41, R-0101): the words OK compares a name with (the
    // pointer table at `$83:8537` and the words) and the refusal it prints (`$80:A4C9`). Empty in
    // an older pack, where every name is accepted at once.
    std::span<const std::uint8_t> name_check_words, name_refused_text;
};
FrontEndContent front_end_content(const ClassicContentPack& pack);

// The main menu's entries, in `$009B` order (COVERAGE-ROADMAP), and the demo it starts when idle;
// then where the main menu's WIPE RAM code leads (not a `$009B` value): its menu (`$80:A9B4`,
// R-0092). The other code plays HUNTER's ending in the front end (`$80:F0D6`, HUNTER-ENDING).
enum class FrontEndMode : std::uint8_t {
    one_player,
    two_player,
    versus,
    league,
    options,
    demo,
    wipe_ram
};

// The menu arrow ($80:FAF5): position and target in sixteenths of a pixel, and its spin.
struct MenuArrow {
    std::uint16_t x{}, target_x{}, y{}, target_y{}; // $0C60, $0C62, $0C68, $0C6A
    std::uint8_t spin{};                            // $00C6, 31 down to 0
};

// The palette cycle the NMI runs from the title on ($80:FA60).
struct PaletteCycle {
    std::int8_t delay{}; // $00C8: frames to the next step, 6 down to 0
    std::int8_t phase{}; // $00C9: 3 down to 0
    bool running{};      // the NMI hook is installed and NMIs are enabled
    // The timer's demo return enables NMIs with one already pending, and the hook's first frame
    // runs it twice (`$00C8/$00C9` go 0/0, then 5/3), except after the first demo and in a cycle
    // whose title was short: the sound processor's timing decides both (R-0088).
    bool pending_nmi{};
};

// The NMI hook `$80:F622` slides the main menu's logo (BG1) up while a screen is on top of it
// and back down after.
struct LogoScroll {
    std::uint8_t offset{}; // $00AD: BG1's vertical offset, 0 to 0x52 in steps of 2
    bool raised{};         // $77:0742 bit 1: slide up (set) or down
};

// The slide between two screens' texts ($80:E233 forward, $80:E27E back): BG2's map is two
// 32-column halves; the new text is copied into the hidden half, which scrolls into view.
struct ScreenSlide {
    std::int8_t countdown{-1}; // $0076: passes left, 38 down to 0, then -1
    std::uint8_t speed{};      // $00A1: pixels a pass, 1 up to 8 and back down (256 in all)
    bool back{};
    std::uint16_t scroll{}; // $0090: BG2's horizontal offset (R-0055)
    std::uint16_t hidden_half{0x1400}, shown_half{0x1000}; // $00A8, $00AA: VRAM words
};

// The main menu's decoration animator ($83:9A1E), which a forward slide runs once a pass. Its
// objects (entries 96-114) are all hidden then, so only the OAM buffer shows it.
struct MenuDecorations {
    std::uint8_t delay{};      // $0089's low byte (the main menu's idle count): 2 down to 0
    std::uint8_t pair_step{};  // $0193: entries 96-97's tile, 7 down to 0
    std::uint8_t pair_cycle{}; // $0194: entries 98-99's tile, a step each time $0193 wraps
    std::uint8_t trio_step{};  // $0191: entries 112-114's tiles, 7 down to 0
    std::uint8_t wave_delay{}; // $008B: 1 down to 0
    std::array<std::uint8_t, 8> wave{}; // $0187-$018E: entries 104-111's tiles, 19 down to 0
    std::uint8_t sway{};                // $0192: entries 100-103's columns, 19 down to 0
};

// The menus' movement latches, the byte $008F: a direction is held since it last moved the
// arrow. The main menu, PICK TRACK and NOW PLAYING write the whole byte, 1 or 0 (`moved`); PICK
// YOUR UNI and PICK TOUR keep Up and Down apart in bits 3 and 2.
struct MenuLatches {
    bool moved{}, up{}, down{};
};

// PICK YOUR UNI ($80:CB04): 16 riders in two columns of eight, rider r at row r / 2, column
// r % 2. The column is the arrow's x target's.
enum class RiderMenuPurpose : std::uint8_t { normal, rename_player, define_player, league_members };

struct RiderMenu {
    std::uint8_t rider{};     // $017D: the rider chosen last; the arrow starts on it
    std::uint8_t row{};       // $000E
    std::uint16_t intro{};    // $0076: the uni's build-up, picture intro / 2; 0 once it loops
    std::uint8_t idle_step{}; // $0190: the loop's step, 39 down to 0
    std::uint16_t picture{};  // the uni picture built for the next frame ($83:8E3A)
    bool back{};              // left with Y or X rather than chosen
    bool returning{};         // entered back from PICK TOUR ($00AC != 2): slides back in
    bool second{};            // 2P/VS: port 2 chooses a distinct second rider (R-0071)
    // `$005A` is `$00AA`, the shown half: after 2P's or VS's first pick the second title is
    // printed in place and the loop's text goes to the half on screen (R-0095).
    bool text_to_shown{};
    // VS after the champions (`$80:C054-C0C2`, R-0095): the race's loser picks a challenger into
    // its own slot, with its own pad (`$83:952E`/`$83:9543`); the winner cannot be picked.
    bool challenger{};
    bool challenger_for_rider_one{}; // the player won: pad 2 picks rider 1 (`$017F`)
    // $0010 bit 0: a choice (B, Start or A) or Y or X is not taken until all five are released
    // ($80:CD1E-CD2B). Only the league's member picker sets it, from its start ($80:9D11) and
    // after each mark ($80:9D72, $80:9D96).
    bool choice_latched{};
    RiderMenuPurpose purpose{}; // OPTIONS reuses the picker for an existing player
};

// $80:A1F2-A529: the shared four-row name keyboard. Offsets are signed pixel steps;
// the reference keeps the input buffer in work RAM $00DC and leaves its stale tail intact.
struct KeyboardEditor {
    // $00DC-$00EE: the name, its FF FF end and what the buffer held before; a league's commit
    // copies all 19 bytes ($80:9E9D-9EA2), a rider's name the first 8 ($80:D4A0-D4B1).
    std::array<std::uint8_t, 19> scratch{};
    std::int16_t offset_x{-96}, offset_y{-24}; // $007C, $007E
    std::uint8_t length{};                     // $008D
    // $004B: one more than the longest name, 9 for a rider ($80:D487), 18 for a league
    // ($80:9E78); a character is typed only while length + 1 is below it ($80:A44C-A451).
    std::uint8_t length_limit{9};
    // $008F as the keyboard uses it: a bit per input held since it last acted, Left 0x01, Right
    // 0x02, Down 0x04, Up 0x08, a choice 0x10, Y or X 0x20; a frame with none of the keyboard's
    // inputs held clears it. The keyboard starts with the choice's bit set ($80:A1F4).
    std::uint8_t latches{0x10};
    // $0076: frames before a held Left or Right moves again, 18 after its press, then 6.
    std::uint8_t repeat_wait{};
    // OK's name check (`$83:84D9`, R-0101): the frames it still runs past OK's frame, and whether
    // it refuses the name (`$0094` cleared, `$80:A4C4`).
    std::uint8_t check_frames{};
    bool check_refused{};
};

// DEFINE LEAGUE ($80:9BC4-9EBC): six slots, each with a 16-rider membership mask.
// The picker stores its bits in reverse screen order, bit 15 for MIKE through bit 0 for STEVE.
struct LeagueSetup {
    std::uint8_t slot{};     // $00CC, 0-5
    std::uint16_t members{}; // $00D2, selection currently shown
    std::uint16_t previous_buttons{};
    // $80:9E3C; R-0073: the last membership marker's text position survives into name scratch.
    std::uint8_t marker_column{3}, marker_row{4};
    // `$80:9D66-9D6A`: the last marker's two characters, an X and a print stop (0xFB) for a
    // member, two underscores once unmarked; the league's name keeps them after a short name
    // (`$00E1-00E2`, SAVE-IMAGE-REMAINDER-2).
    std::array<std::uint8_t, 2> marker_characters{'X', 0xfb};
    bool editor_active{};
    std::array<unsigned, 8> award_rows{};
    std::array<std::uint8_t, 8> award_riders{};
    std::array<std::uint16_t, 8> award_points{};
    std::array<std::uint16_t, 3> podium_poses{0x0a45, 0x0a4d, 0x0a55};
    std::uint16_t podium_phase{};
    // $1365: the podium loop's passes counted to 8; the first three start the music ($82:DEBC-DEFE,
    // R-0099). A race leaves it 0x7F or 0xFF (`$83:CA02`, `$83:CA69`); a work-RAM clear on the
    // podium entry's frame 7, 12 frames before the session, leaves it 0 (all 17 probed podiums).
    std::uint16_t podium_music_passes{};
    bool after_podium{}; // $80:BEC6-BEE2: a tour choice goes straight to NOW PLAYING
    bool awards_press_seen{}, awards_left{}; // `$80:C206`'s press on two frames running
    bool more_pairs{}; // `$80:AFC3-AFE7`: another pair races before the awards
    // `$00AC` = 2 at the standings (`$80:A66F-A67A`): back from NOW PLAYING (`$80:BF05`), the
    // standings slide back in; from anywhere else `$00AC` is 1 and they slide forward (R-0098).
    bool table_slides_back{};
    // The standings' entry frames still to run without a frame wait: a print of five or more
    // rows runs past its frame (R-0102).
    std::uint8_t table_frames_late{};
    bool slots_slide_back{}; // `$00AC` != 1 at the slots (`$80:EF7B`): back from PICK TOUR
};

// Where PLAYER SCORES (`$80:DACF`) and GROUP TABLES (`$80:DDFC`) are (R-0097).
enum class ScoresPhase : std::uint8_t {
    entering,  // the print and the forward slide, fixed frames
    slid_in,   // PLAYER SCORES' window, icon and first figures, fixed frames
    reprinted, // the figures printed again: the rider's colours and the text next ($80:DB8F)
    releasing, // `$80:C24C`: both pads released before the loop goes on
    running,   // the loop: the bars and the pad tests
    pressing,  // `$80:C206` on PLAYER SCORES' way out
    leaving,   // the way back to RECORDS, the back slide
};

// TRACK RECORDS' grid (`$80:D5E6`, R-0100): BG2's two HDMA tables, the wipes that open and close
// them, and the grid's scroll, which eases between rows.
struct TrackRecordsGrid {
    // $0C70-$0C95: BG2VOFS's table (channel 5) then BG2HOFS's (channel 6), from `$80:ECD1` or
    // `$80:ECF7`.
    std::array<std::uint8_t, 38> tables{};
    bool hdma_on{};                        // HDMAEN = 0x60
    std::uint8_t wipe_left{};              // $0076: the wipe's passes left, 0x38 down to 0
    std::int8_t wipe_speed{};              // $00A1: the grid's horizontal step a pass
    std::uint16_t scroll{};                // $0000: the grid's vertical offset, a row on 16 pixels
    std::uint8_t speed_step{};             // $0002: 0-10 into the speed table, 5 still
    std::uint8_t drive{};                  // $0078: 0 faster down, 1 easing to rest, 2 faster up
    std::uint8_t column{};                 // $0076 in the loop: the track in each tour, 0-4
    bool right_latched{}, left_latched{};  // $008F bits 0 and 1
    std::array<std::uint8_t, 3> holders{}; // $00BC, $00BE, $00C0: the shown records' holders
};

// HIGH SCORES (`$80:D7CD`, R-0100): the screen's steps after its slide.
enum class HighScoresPhase : std::uint8_t {
    entering, // the print and the forward slide
    colours,  // the leaders' colours, three frames
    pressing, // `$80:C206`
    leaving,  // the back slide to RECORDS
};

struct RecordsDetail {
    std::uint8_t category{}; // the RECORDS menu's 0-3 choice
    TrackRecordsGrid grid{};
    HighScoresPhase high_scores{};
    // PLAYER SCORES and GROUP TABLES (R-0097). Their rider is `FrontEndState::options_rider`
    // (`$00CA`) and their league `LeagueSetup::slot` (`$00CC`): both screens start on the last.
    ScoresPhase phase{};
    std::uint32_t phase_start{}; // the script frame the phase began on
    // $0151 + row (PLAYER SCORES), $0175 + row (GROUP TABLES): each bar's end object's x target.
    std::array<std::uint8_t, 8> bar_targets{};
    std::uint8_t window_left{}, window_right{}; // $007A, $007B: the bars' object window
    // The hidden half (`$00A8`) the loops set aside while they upload to the half on screen
    // through it ($80:DB18-DB1D, $80:DED4-DED9) and put back to leave ($80:DC15, $80:DFA3).
    std::uint16_t hidden_half{};
    bool press_seen{};      // `$80:C206` saw a press on its last frame
    bool group_reprinted{}; // GROUP TABLES printed again: the next frame uploads the text
    // RECORDS' entry frames still to run without a frame wait: `$83:97BD`'s statistics with
    // RECORDS' print can run past OPTIONS' choice frame (R-0102).
    std::uint8_t statistics_frames_late{};
};

// The one-player records the menus read from SRAM, as a cold start leaves them (`$80:8C4E`):
// no levels or done tracks, no medals but HUNTER's 2 for every rider (`$83:9464`), every
// rider's best 9:59.99 on the races (0 on the stunt events, `$83:9340`), no record times
// (`$83:936E`) and SOMEONE holding every record (`$83:93D8`). The result screen and the scoring
// change them (R-0057).
struct OnePlayerRecords {
    // $77:000C-016B: 22 sixteen-byte name records. The first 16 can be edited in OPTIONS;
    // the rest include non-player display names. The original keeps the whole table in SRAM.
    std::array<std::uint8_t, 352> rider_names{};
    std::array<std::uint8_t, 192> league_names{};  // $77:016E, six 32-byte names
    std::array<std::uint16_t, 6> league_members{}; // $77:02B2, rider bit per slot
    // $77:02BE: the members words' checksum (`$83:9157-916A`); no reader (R-0111). Native stores
    // the edited slot's members there, the sum only while the other slots are empty.
    std::uint16_t league_members_checksum{};
    // $77:02C0 + 32 * slot + 4 * row + 2: eight league score words per slot.
    // $77:02C0 + 32 * slot + 4 * row: played counters; scratch sorting indices are separate.
    std::array<std::array<std::uint16_t, 8>, 6> league_played{};
    std::array<std::array<std::uint16_t, 8>, 6> league_scores{};
    std::array<std::array<std::uint8_t, 8>, 6> league_pairings{}; // $77:05E8, rank order
    std::array<std::uint8_t, 6> league_pair_cursor{};             // $77:0678, next pairing offset
    std::array<std::array<std::uint16_t, 8>, 6> league_event_totals{}; // $77:0618, pairing order
    std::array<std::uint16_t, 6> league_best{}, league_best_holder{};  // $77:0684/0686
    std::array<std::uint8_t, 6> league_tracks{};                       // $77:067E, current event
    bool league_cycle_complete{}; // $77:0742 bit 13: podium before the next tour
    bool league_naming{};         // $77:0742 bit 1 while the league keyboard is active
    bool group_table_shown{};     // $77:0742 bit 5 while GROUP TABLES shows (`$80:DEA9`, R-0097)
    // $77:0742 bits 2, 3 and 8 (R-0105). A race copies bits 2 and 3 into `$77:0750` (`$80:9A05`);
    // native takes those from the race's mode, so here they only go into the saved image.
    // Bit 2: VS chosen (`$80:BF96`), cleared on the way to NOW PLAYING in 1P and the league
    // (`$80:BC38`, `$80:BEEC`) and at 2P's race (`$80:BD6D`).
    bool versus_chosen{};
    // Bit 3: the second rider is a human, set by 2P's and VS's second pick (`$80:BD10`,
    // `$80:BF94`) and NOW PLAYING (`$80:B297-B2FD`), cleared by 1P's pick (`$80:BBCC`).
    bool second_human{};
    // Bit 8: `$80:9805` has parked the result's objects; a lap graph clears it (`$80:98CF`), an
    // award or a tour's ending sets it (`$83:A569`, `$83:A676`).
    bool result_objects_parked{};
    std::array<std::uint8_t, 16> tour_levels{}; // $77:10D3 + rider: 0-3, the tours open
    std::array<std::uint8_t, 160> medals{};     // $77:069C + 16 * tour + rider: 0, or 1-3
    std::array<std::uint8_t, 50> tracks_done{}; // $77:1075 + track: won in the current run
    std::array<std::uint16_t, 800> best{};      // $77:0829 + 2 * (50 * rider + track)
    // The top three records by track: times $77:0422/0486/04EA + 2 * track, holders
    // $77:0550/0582/05B4 + track (a rider, or 16, SOMEONE).
    std::array<std::array<std::uint16_t, 50>, 3> record_times{};
    std::array<std::array<std::uint8_t, 50>, 3> record_holders{};
    // $77:0230 + 8 * rider: races, wins, losses without a time, stunt points. Sixteen riders; a
    // computer opponent keeps none (`$77:02B0` is their checksum, `$83:90F4`).
    std::array<std::array<std::uint16_t, 4>, 16> statistics{};
    // VS (R-0095): races `$77:0380 + 4 * rider` and wins `$77:0382 + 4 * rider`, which every VS
    // result counts (`$83:9229`), and today's wins `$77:0400 + 2 * rider`, which every boot
    // clears (`$83:8B23`); VS CHAMPIONS ranks and shows them. Defining a player clears its own
    // (`$83:9BE1-9BF9`).
    std::array<std::uint16_t, 16> versus_races{}, versus_wins{}, versus_today{};
    // $77:10F9 and $77:10FB: the races and wins VS CHAMPIONS last took a percentage from
    // (`$80:F974-F986`, `$83:9D80`), as they were left halved.
    std::uint16_t versus_percentage_races{}, versus_percentage_wins{};
    std::uint16_t player_wins{};   // $77:10A9: the player's wins; 2P's NOW PLAYING prints both
    std::uint16_t opponent_wins{}; // $77:10AB: a rider opponent's wins
    bool race_lost{};              // $77:0742 bit 12: the last race was lost
    // $77:1073: 3 from a rider's choice (0 before, after a cold start), one less after a loss;
    // nothing reads it (R-0057, R-0067).
    std::uint16_t tries{};
    // $77:10FD: the level PICK TOUR is still to reveal, which the unlock rule writes whenever a
    // count matches; PICK TOUR first draws the level below it (R-0062).
    std::uint8_t pending_reveal{};
    // $77:1116: bit r once rider r's tutorial hints have ended in a race ($83:CE2C); a race
    // starts its hints only without its rider's bit ($82:D94C, R-0061).
    std::uint16_t tutorial_bits{};
    // $77:10D0: the title's code was entered (`$80:F5C0-F60D`): every level is 3 and HUNTER's
    // ending shows the CHEAT! page, until the next boot's title (`$80:F564`) puts back the levels
    // saved at `$77:10E3` and clears the flag.
    bool cheat{};
    std::array<std::uint8_t, 16> levels_before_cheat{}; // $77:10E3 + rider
    // $77:10B1: the race song counter, 0 after a cold start; every race's sound load
    // increments it modulo 6 and plays the song it names (`race_song_resource`, R-0076).
    std::uint8_t race_song_counter{};
    // $77:10C8: the last idle demo's track; the next is the following race track below 40
    // (`$80:949C-94B8`, R-0087).
    std::uint8_t demo_track{};
    // $77:1115: 1 when the last idle demo was a split race; each demo flips it (`$83:C91C-C937`).
    std::uint8_t demo_split{};
    // $77:111A: the races left that run HUNTER's tag effects and opponent tier on any track. A
    // first rider named "faedine" sets 3 at a race's setup, each setup first counts one down
    // (`$83:FB8A`), and the idle demo clears it (`$83:C914`; R-0094).
    std::uint8_t hunter_races{};
};
OnePlayerRecords cold_start_records();

// The cartridge RAM, `$77:0000-1FFF` (cartridge_ram.hpp).
using CartridgeImage = std::array<std::uint8_t, 0x2000>;

// PICK TOUR ($80:E550): the tours in two columns of four, HUNTER below. The cursor is 2 * row +
// column; 8 is HUNTER, 9 HUNTER reached from the right column.
struct TourMenu {
    std::uint8_t tour{};   // $00D0: the tour chosen last; the arrow starts on it
    std::uint8_t cursor{}; // $009B
    std::uint8_t track{};  // $00CE: the track chosen (and raced); the tour's first on PICK TOUR
    std::uint8_t medal{};  // $77:10D1: the rider's medal on the chosen tour
    bool back{};           // left with Y or X
    bool returning{};      // entered back from PICK TRACK, from `$80:E550`: no first loads
    bool slides_back{};    // slides back in ($00AC != 2 on `$80:E550`'s path)
    bool revealing{};      // after the slide, the new tours are being shown (R-0062)
};

// A race's times as the race engine hands them back when its result load begins (R-0057): the
// riders' totals in hundredths, `$77:0769` and `$77:07D3`, and for a lap race (race mode
// `$77:074B` = 1) their ten lap slots, `$77:0755` and `$77:07BF`. A slot not run, or a total not
// finished, is 0xEA60 or more in the original; the native race stores exactly 0xEA60.
struct RaceTimes {
    std::uint16_t player_total{0xea60}, opponent_total{0xea60};
    bool lap_race{};
    std::array<std::uint16_t, 10> player_laps = filled_laps(), opponent_laps = filled_laps();
    // The race's tutorial hints ended (or never ran): the rider's bit is set in `$77:1116`.
    bool tutorial_hints_over{};
    bool opponent_tutorial_hints_over{};
    // A stunt event (race mode 2, R-0066): the riders' scores `$77:07BB` and `$77:0825` and the
    // player's trick tallies `$77:076B-07BA`, which the stunt result shows. The opponent's tallies
    // (`$77:07D5`) are only shown to a second player (not recovered).
    bool stunt_event{};
    std::array<std::uint16_t, 2> league_tricks{}, league_wipeouts{};
    std::uint16_t player_score{}, opponent_score{};
    std::array<std::array<TrickTally, trick_family::columns>, trick_family::count> player_tallies{},
        opponent_tallies{};

private:
    static constexpr std::array<std::uint16_t, 10> filled_laps() {
        std::array<std::uint16_t, 10> laps{};
        laps.fill(0xea60);
        return laps;
    }
};

// One of the lap graph's twenty dots (R-0058): its position, target and velocity in 12.4 pixels,
// `$0CF0`, `$0DE0` (x, y), `$0D2C`, `$0E1C` (the targets) and `$0D68`, `$0E58` (the velocities).
struct LapGraphDot {
    std::uint16_t x{}, y{}, target_x{}, target_y{}, velocity_x{}, velocity_y{};
};

// The medal award's animation (`$83:AFF6-B093`), three frames a step: the build, the upload and
// the pads, the test; the step that brings the medal's second art takes three more.
enum class AwardPhase : std::uint8_t {
    build,
    upload,
    second_art_low,
    second_art_high,
    bounce,
    test
};

// A tour's completion (R-0059): the award screen and its way back to PICK TOUR.
struct TourAward {
    std::uint8_t medal{};      // raised to: 1 bronze, 2 silver, 3 gold; 4 if already gold
    std::uint16_t step{};      // $77:10C9: the rider's pose step
    std::int16_t medal_step{}; // $77:10CB: the medal's step, from -5
    std::uint16_t pose{};      // the rider's pose for the next upload (`$83:8E3A`)
    std::uint16_t pads{};      // $0072 as the last upload read it
    AwardPhase phase{};
    std::uint32_t exit_frame{}; // frames since the press was seen, 0 before
    bool after_completion{};    // PICK TOUR was entered from the scoring (`$83:88CD`)
};

// A tour's gold ending (`$83:88FD`, R-0062): a scripted animation that reads no pad. Its counters
// are the cartridge RAM's `$77:10C9`, `$10CB` and `$10A7`.
struct TourEnding {
    std::uint8_t tour{};         // $00D0: the tour completed
    std::uint16_t step{};        // $77:10C9
    std::uint16_t count{};       // $77:10CB
    std::uint16_t drop{};        // $77:10A7
    std::uint16_t pose{};        // the pose built into `$0CF0`, sent by the next upload
    std::uint16_t second_pose{}; // the pose built into `$16F0` (BOUNDER, SPRINTER)
};

// HUNTER's gold ending (`$83:AB9A`, HUNTER-ENDING): newspaper pages rolled in by HDMA, the credits
// and a soft reset. Each part counts its frames from the frame the part before it ended (the
// first from the scoring frame, or from the main menu's code).
enum class HunterEndingPart : std::uint8_t {
    first_page,  // the fade, DAILY NEWS (or CHEAT!) rolled in, then its wait
    second_page, // SPEEDKING rolled in, then the timed wait
    credits,     // the fade, the credits' loads, the fade in and their loop
    leaving,     // the fade, then the soft reset
};
struct HunterEnding {
    HunterEndingPart part{};
    std::uint32_t part_start{}; // the script frame the part counts from
    bool cheat_page{};          // `$77:10D0` was set: one CHEAT! page instead of the two
    bool both_pads{};           // entered from the main menu, where `$80:B6D3` reads pad 2 too
    // $0C70-$0CDD: the reveal's HDMA tables in work RAM, BG1VOFS's (72 bytes) then INIDISP's.
    std::array<std::uint8_t, 110> reveal_tables{};
    bool reveal_on{};          // HDMAEN = 0x60: channels 5 and 6 read the tables
    bool press_seen{};         // $80:C202 saw a pad on its last pass
    std::uint16_t pose_step{}; // $0036: the credits' pose step, 0 to 0x5F
};

// The stunt result's tally (`$80:F669-F813`), column by column (x1 to x4): each pass raises every
// row's shown count by one towards its tally; a pass that raises none adds the column's points to
// the total. Each pass waits 7 frames and each column's total 13, less after a press. The player's
// tally runs first; with two humans rider 1's runs after it, three columns to the right
// (`$80:F283-F2A4`, R-0095).
struct StuntTally {
    std::uint8_t rider{};  // whose tally: 0 the player's (X = 0), 1 rider 1's (X = 0x6A)
    std::uint8_t column{}; // 3 - `$0076`: 0-3 (x1-x4), 4 once all are added
    std::array<std::uint16_t, trick_family::count> shown{}; // $00B2-$00BA, by row
    std::uint16_t total{};                                  // $00C0: the columns added so far
    std::uint8_t frames_waited{};   // frames since the last pass (or column total)
    bool column_total_shown{};      // the wait is the column total's (`$80:F7B9`), not a pass's
    std::uint32_t finished_frame{}; // the script frame the last column's wait ended, 0 before
    std::uint16_t pads{};           // pad 1's word as `$80:D1EC` last read it (`$0072`)
    std::uint16_t second_pads{};    // pad 2's (`$0074`)
};

// The result screen (`$80:951C`): the one-run result (`$80:CE90`) and its waits for a press, the
// lap result (`$80:8D6E`) and its graph, which the first press leaves, or the stunt result
// (`$80:F0EE`), its tally and the one-run result's waits.
struct RaceResult {
    RaceTimes times{};
    bool released{};   // `$80:C24C` has seen both pads released
    bool press_seen{}; // `$80:C206` saw a press on the last frame
    // How many times or scores `$80:C786` placed in the track's top three; each placing runs the
    // checksums (`$83:90F4`) again.
    std::uint8_t records_placed{};
    // In a league, the exit frames of the pair's count and of the standings' frame wait
    // (`league_exit_frames`, R-0102), set on the exit's frame 1.
    std::uint32_t league_count_frame{}, league_standings_frame{};
    std::array<LapGraphDot, 20> dots{}; // the player's laps, then the opponent's
    StuntTally tally{};                 // a stunt result's
};

// PICK TRACK ($80:E84E): the tour's five tracks, then (in 1P) the medal line, which steps the
// medal to race for.
struct TrackMenu {
    std::uint8_t cursor{}; // $009B: 0-4 the tracks, 5 the medal line
    bool medal_latched{};  // $77:10D2: the medal line has stepped on this press
    bool medal_stepped{};  // it stepped this frame: the next frame shows it ($80:EA8F)
    // $77:10A7, a word: the done-track markers' animation, 13 down to 0; a later boot goes on
    // from any saved word, an ending's fall counter included (SAVE-IMAGE-REMAINDER-2).
    std::uint16_t marker_step{};
    bool back{};
    bool returning{}; // entered back from NOW PLAYING ($00AC == 2): slides back in
};

// NOW PLAYING ($80:B18D): the rider against the opponent on the chosen track, Race or Exit.
enum class NowPlayingChoice : std::uint8_t { none, race, exit, back };
struct NowPlaying {
    std::uint8_t opponent{0x10};  // $017F: BRONSEN, SILVIA, GOLDWYN (0x11-0x13) or ANTI-UNI 0x14
    std::uint8_t record_holder{}; // $018F
    NowPlayingChoice choice{};
    // $0072 as the choice's frame read it (`$80:D1EC`): pad 1. The fade reads no pad and the race
    // keeps the menus' work RAM aside, so the stunt result's first tally pass reads it
    // (`$83:987D`, `$80:F758`).
    std::uint16_t choice_pads{};
    // `$00CA` as NOW PLAYING's print began (`$80:B194` pushes it); Race and Y or X pull it back
    // (`$80:B4BF-B4C0`, R-0100).
    std::uint8_t pushed_rider_word{};
};

struct MainMenu {
    std::uint8_t selection{}; // $009B
    std::int16_t idle{};      // $0089: frames left before the demo
};

// The WIPE RAM menu and its warning (`$80:A9B4`, R-0092): the answer, and the press waits after
// its message (`$80:C24C`, `$80:C206`).
struct WipeRamMenu {
    bool returning{};  // $00AC != 1: the menu slides back in (after an answer)
    bool reset{};      // the answer was Select+Y+A: the cartridge RAM was wiped
    bool released{};   // `$80:C24C` has seen both pads released
    bool press_seen{}; // `$80:C206` saw a press on the last frame
};

// Where the front end is. The boot, the steps between screens and the way back to the main menu
// are scripts of fixed frames, counted by `FrontEndState::script_frame`.
enum class FrontEndScreen : std::uint8_t {
    boot,              // power-on to the main menu (R-0054)
    main_menu,         // $80:ABC8's loop
    rider_menu_entry,  // $80:BB9C and $80:CB04's set-up: the names printed and slid in
    rider_menu,        // $80:CBC8's loop: PICK YOUR UNI
    rider_menu_exit,   // $80:F4E9, after a choice or Y
    main_menu_return,  // $80:ACD5 with $00A7 set: the main menu slid back in
    tour_menu_entry,   // $80:A858, $80:A82B and $80:E550's set-up: the tours slid in
    tour_menu,         // $80:E5B4's loop: PICK TOUR
    track_menu_entry,  // $80:E84E's set-up: the tracks slid in
    track_menu,        // $80:BAA4's loop: PICK TRACK
    track_menu_exit,   // $80:E9FC, after a choice or Y
    now_playing_entry, // $80:B18D's set-up: the match slid in
    now_playing,       // $80:B467's loop: NOW PLAYING
    race_fade,         // $80:9885 after Race, then the race
    race,              // the race engine runs; the front end waits for `return_from_race`
    race_return,       // $80:99A4 after the race: the early loads and the main menu's screen again
    race_result,       // $80:951C: the result screen, its fade and the waits for a press
    race_result_exit,  // $80:BC68-BC7E: leaving the result, the records and the scoring
    tour_award,        // $83:881B: a tour's completion, the medal award `$83:AEF6`, the restore
    award_return,      // $80:BC7B after PICK TOUR's return from a completion: `$80:A858`
    race_restart,      // $80:88DD: the race restarted from its pause menu, back to NOW PLAYING
    tour_ending,       // $83:88FD: a gold medal's ending, then the award's way back to PICK TOUR
    hunter_ending,     // $83:AB9A: HUNTER's gold ending, then the soft reset to the boot
    hunter_code,       // $80:F0D6: the main menu's code, 31 frames, then HUNTER's ending
    stunt_result,      // $80:F0EE: a stunt event's result, its tally and the waits for a press
    demo_title,        // the idle demo's native title display before a race
    demo_return,       // the idle demo's return to the main menu
    local_continue_entry, // the five choices after a 2P result or VS challenger
    local_continue,
    vs_champions_entry, // the VS ranking after a result
    vs_champions,
    options_entry, // $80:B626, five OPTIONS choices sliding in
    options_menu,
    options_return, // $80:D566 back from RECORDS to OPTIONS
    records_entry,  // $80:D525, five RECORDS categories sliding in
    records_menu,
    rename_entry, // $80:D468, keyboard and prompt sliding in
    rename_keyboard,
    rename_commit,
    rename_return,
    define_player_warning_entry,
    define_player_warning,
    define_player_after_confirm,
    league_slots_entry,
    league_slots,
    league_warning_entry,
    league_warning,
    league_table_entry,
    league_table,
    league_awards,
    league_podium_entry,
    league_podium,
    league_podium_exit,
    league_continue_entry,
    league_continue,
    records_detail_entry,
    records_detail,
    records_detail_exit,
    wipe_ram_menu_entry,    // $80:A9B4 and $80:EF4D: WIPE RAM and MAIN MENU slid in
    wipe_ram_menu,          // $80:B93C's loop
    wipe_ram_warning_entry, // $80:AA1B-AA35: the warning slid in, the logo up
    wipe_ram_warning,       // $80:AA38-AA62: Select+Y+A wipes, most other buttons cancel
    wipe_ram_answer,        // the wipe, then its message or "nothing done", and a press
    credits_picture,        // $83:FAE0: a first rider named "credits": the picture, then a restart
    vs_rematch,             // $80:C02C: a VS tie, REMATCH and a press, then NOW PLAYING again
};

// What `$83:9894` saves before a race (work RAM `$0000-$019D`) and `$83:987D` puts back after
// it: the menus' words, the palette cycle's counters, the logo's offset, the arrow's spin.
struct SavedMenus {
    MainMenu menu{};
    PaletteCycle cycle{};
    std::uint8_t logo_offset{};
    ScreenSlide slide{};
    MenuDecorations decorations{};
    MenuLatches latches{};
    RiderMenu rider_menu{};
    TourMenu tour_menu{};
    TrackMenu track_menu{};
    NowPlaying now_playing{};
    TextCursor printer{};
    std::uint8_t arrow_spin{};
};

struct FrontEndState {
    std::uint32_t frame{}; // frames since power-on; the next update is this frame
    // The boot's first frame: 0, or the frame of the last soft reset (`JML $80:8858`), after
    // which the sound program's upload ends later than at power-on, and the boot's frames 97-403
    // with it (HUNTER-ENDING): 3 frames after the captures' first resets, 2 after a second. The
    // delay depends on the sound processor's state, which native does not model; a laboratory
    // run takes it from the capture, as it takes a race's initialization frame.
    std::uint32_t boot_start{};
    bool after_soft_reset{};
    std::uint32_t reset_upload_delay{3};
    // The cartridge RAM's bytes native keeps no field for (cartridge_ram.hpp): what power-on
    // finds (`$FF` in the reference core, or a saved image), then the cold start's or the saved
    // image's. `records_kept`: the boot found the signature and skipped the wipe (SAVE-FILES).
    CartridgeImage cartridge = [] {
        CartridgeImage image;
        image.fill(0xff);
        return image;
    }();
    bool records_kept{};
    std::uint8_t title_code_step{}; // the title code's words matched so far (`$80:F5C0`)
    FrontEndScreen screen{};
    std::uint32_t script_frame{}; // frames since the current script began
    SnesVideoMemory video{};
    SnesVideoRegisters registers{};
    // The colours HDMA writes during this frame's picture; they stay in CGRAM after it.
    std::vector<SnesLineColour> line_colours;
    // The registers HDMA writes during this frame's picture; the last writes stay after it.
    std::vector<SnesLineRegister> line_registers;
    std::array<std::uint8_t, 544> oam_buffer{}; // $0A00, copied to OAM by DMA
    TextMap text{};                             // $0200, copied to BG2's map
    TextCursor printer{};                       // $009F and $00B0, kept between prints
    MenuArrow arrow{};
    PaletteCycle cycle{};
    LogoScroll logo{};
    ScreenSlide slide{};
    MenuDecorations decorations{};
    MainMenu menu{};
    MenuLatches latches{};
    RiderMenu rider_menu{};
    KeyboardEditor keyboard{};
    // The rider name DEFINE PLAYER's warning printed (`$80:C12A-C1EA`, its F8 operand): the
    // printer's scratch keeps it at `$00DE`, the keyboard's buffer, until the name is typed over
    // it (R-0117). Empty when the warning has not printed since the rename picker.
    std::array<std::uint8_t, 8> warned_name{};
    bool warned_name_printed{};
    LeagueSetup league{};
    RecordsDetail records_detail{};
    WipeRamMenu wipe_ram{};
    std::uint8_t second_rider{}; // $017F, second human chosen by port 2 (R-0071)
    // $00CA: the rider OPTIONS works on: DEFINE or RENAME PLAYER's pick ($80:C139, $80:D457),
    // which leaves `$017D` (`RiderMenu::rider`) as it was, and PLAYER SCORES' rider, which starts
    // from it ($80:DACF) and changes with Up and Down (R-0097).
    std::uint8_t options_rider{};
    // $77:0742 bits 9 and 10, the menus' pad gate: the pad tests (`$80:B6D3-B82B`, `$80:B8F1`)
    // skip pad 1 while bit 9 is set and pad 2 while bit 10 is. `$83:9543` leaves pad 1 alone,
    // `$83:952E` pad 2 alone, `$83:9558` lets both in: the main menu opens both ($80:ABC8); a
    // rider pick from it takes pad 1 ($80:BBA5, $80:BCC8, $80:BF4E), 2P's and VS's second pick
    // pad 2 ($80:BCEB, $80:BF6B), and after it both again ($80:BD08, $80:BFB7), so PICK TOUR,
    // PICK TRACK and NOW PLAYING take either pad with two humans (and in a league) and pad 1 in
    // 1P. A VS challenger's pick takes the picking pad ($80:C087, $80:C09C) until the
    // continuation's choice ($80:C0E0). R-0095.
    bool pad_one_ignored{}, pad_two_ignored{};
    // The two-human continuation's way back (R-0095): Y on the first screen a choice opened
    // returns to the continuation with the menu's back slide ($80:ADFA, `$00AC` = 2): NOW PLAYING
    // after NEXT or SAME TRACK ($80:AECE-AEDA), PICK TRACK after SELECT TRACK ($80:AEF3-AF03),
    // PICK TOUR after SELECT TOUR ($80:AF1B-AF2B).
    FrontEndScreen continuation_back{FrontEndScreen::boot};
    bool continuation_returning{};
    // `$00AC`, the menus' slide word, as the 2P and VS loops leave it (R-0095): 2 from a rider
    // pick into PICK TOUR ($80:BBFF, $80:BFBD), NOW PLAYING's Y ($80:BC4F, $80:BFEA, $80:AF0E,
    // $80:AF47), the continuation's Y ($80:ADFA) and SELECT TOUR ($80:AF1D); 1 from a tour chosen
    // ($80:BC10, $80:BFCE, $80:AF2E), PICK TRACK's Y ($80:BC05, $80:BFC3, $80:AF3A), the
    // continuation ($80:ADF8) and SELECT TRACK ($80:AEF5). The VS challenger's menu slides forward
    // when it is 2 (`$80:CB42-CB48`).
    std::uint8_t slide_word{};
    OnePlayerRecords records = cold_start_records();
    TourMenu tour_menu{};
    TrackMenu track_menu{};
    NowPlaying now_playing{};
    RaceResult race_result{};
    TourAward award{};
    TourEnding ending{};
    HunterEnding hunter{};
    SavedMenus saved{};         // during a race and its return
    bool one_player{};          // $77:10AD = 1: 1P from a rider's choice to the main menu's return
    std::uint8_t demo_cycles{}; // completed idle races since power-on (ATTRACT-DEMO)
    bool demo_split_race{};     // the idle demo now loading or running is a split race ($0DE1)
    // `$77:0742`'s low byte while the idle demo's race holds it (R-0105, R-0111): 0x0A from the
    // setup (`$80:94BC-94C3`), bit 1 cleared on the return's first frame (`$80:A09A`), the
    // menus' bits back on its frame 105 (`$80:94CB`). The image shows it over the fields.
    std::optional<std::uint8_t> demo_option_byte;
    // After a timer exit from the demo races on tracks 20, 24 and 36 the menu's return holds its
    // frame 100 one picture longer (R-0087, measured on two cold laps).
    bool demo_return_held{};
    // A laboratory replay of a capture's title that loads a frame sooner (R-0087): the sound
    // processor's state shortens some titles, and nothing native predicts which.
    bool demo_title_short{};
    // This cycle's title was a short one, so its return has no NMI pending; it has passed frame 133.
    bool demo_title_was_short{}, demo_title_held{};
    std::uint8_t demo_return_wait{};  // extra blank frames after an interrupted demo (R-0070)
    std::uint8_t demo_return_blank{}; // the way back's extra blank frames in all (R-0096)
    bool demo_return_interrupted{};
    bool mode_chosen{};
    // This frame's sound queue work in program order, ending with its `$80:FADF` frame wait
    // (AUDIO-FIRST-RACE, R-0076); each update starts it empty, the caller hands it on.
    AudioCueList sound_cues;
    // The song counter value the race now loading or last loaded plays (`race_song_resource`):
    // the records' counter after its increment on the race's start (R-0077).
    std::uint8_t race_song{};
    // How many frames later than the measured table the race now loading starts: the first race
    // after power-on follows the sound model instead (`first_race_start.hpp`), any other is 0.
    std::int32_t race_start_shift{};
    // For 1P, once NOW PLAYING's Race has faded out: the race is `tour_menu.track` for
    // `rider_menu.rider` against `now_playing.opponent`.
    FrontEndMode mode{};
};

// Controller words as the auto-joypad read gives them (`$4218`, `$421A`): B 0x8000, Y 0x4000,
// Select 0x2000, Start 0x1000, Up 0x0800, Down 0x0400, Left 0x0200, Right 0x0100, A 0x0080,
// X 0x0040, L 0x0020, R 0x0010.
struct FrontEndPads {
    std::uint16_t one{}, two{};
};

FrontEndState start_front_end();
// One frame: its vblank's work, in the original's order. Once a mode is chosen (for 1P, a race)
// the state stops.
void update_front_end(FrontEndState& state, const FrontEndContent& content, FrontEndPads pads);
// The blank title frame every idle demo title after the first holds once (R-0088).
inline constexpr std::uint32_t demo_title_hold_frame = 133;
// Return from an idle demo race on the original's exit frame.
void return_from_demo(FrontEndState& state, std::uint32_t exit_frame, std::uint16_t demo_elapsed);
// The frame the last update produced.
RgbFrame render_front_end(const FrontEndState& state);

// The race NOW PLAYING chose: its track, the rider PICK YOUR UNI chose against NOW PLAYING's
// opponent, and the tutorial hints unless the records hold the rider's bit (R-0061).
ClassicRaceScenario one_player_race_scenario(const FrontEndState& state);
// The race of two humans (2P, VS, a league pair): the riders the menus paired, their tutorial
// hints, and the first rider's medal on the tour for a stunt event's qualifying score.
ClassicRaceScenario local_race_scenario(const FrontEndState& state);
// $82:D978: the race now starting (from NOW PLAYING or the idle demo) runs HUNTER's tag effects
// and tier on any track, because `$77:111A-111B` is not zero (the name "faedine", R-0094).
bool hunter_races_running(const FrontEndState& state);

// The frames between NOW PLAYING's fade and a race's initialization on the laboratory's menu path
// (R-0057, R-0058, R-0077): the race's content load until its sound session's first FF request
// (`race_sound_load_offset`, by track) plus the session's upload until the race's first update
// (`race_sound_upload_frames`, by track and song), less one; a one-player race's (state form).
// The one-argument form keeps the local and league modes' measurements for tracks 0-4 (0 for
// the others), which those modes use until they track the song counter.
std::uint32_t race_loading_frames(ClassicRaceTrack track);
std::uint32_t race_loading_frames(ClassicRaceTrack track, std::uint8_t song_counter);
std::uint32_t race_loading_frames(const FrontEndState& state);
// The frame a race from the menus initializes on, as the laboratory's menu path numbers frames:
// NOW PLAYING's last front-end frame (the state's frame less one) plus the race's loading frames;
// its n-th update is this frame plus n (R-0057, R-0106). 0 when the loading is not measured.
std::uint32_t race_initialization_frame(const FrontEndState& state);
std::uint32_t race_sound_load_offset(ClassicRaceTrack track);
std::uint32_t race_sound_upload_frames(ClassicRaceTrack track, std::uint8_t song_counter);
// The race's load cues' timing for the audio side (`race_sound::loading`).
RaceSoundLoadTiming race_sound_load_timing(ClassicRaceTrack track, std::uint8_t song_counter);
// The race now loading's: a shifted start (`race_start_shift`) lengthens the upload, and leaves
// its request where it is.
RaceSoundLoadTiming race_sound_load_timing(const FrontEndState& state);
// On a race's start: the records' song counter advances and names the race's song ($83:CA08).
void choose_race_song(FrontEndState& state);

// The times the menus take from a native race on its result load's first update: the totals,
// and for a lap race (its scenario's race mode 1) both riders' lap slots.
RaceTimes race_times(const ZoomZooState& race);

// One update of a race started from the menus (R-0060): the times when the race is over for
// them, on its result load's first update, or on the pause menu's confirmed second choice. That
// choice restarts the race on its own (`restart_zoom_zoo`); from the menus it ends it instead,
// the race left as it was and the player's total the pause menu's: 0xEA62 (a restart, back to
// NOW PLAYING) during the countdown, 0xEA61 (a quit) after it.
std::optional<RaceTimes> update_race_for_menus(ZoomZooState& race, const ControllerButtons& buttons,
                                               const ZoomZooContent& content);
std::optional<RaceTimes> update_race_for_menus(ZoomZooState& race, const ControllerButtons& first,
                                               const ControllerButtons& second,
                                               const ZoomZooContent& content);

// The cartridge RAM a race from the menus writes while it loads and runs (R-0111), so a save
// taken during it holds what the original's does. `update_race_loading` on each frame from the
// choice to the race's first update: the song counter on the race's sound load (`$83:CA08`).
// `update_race_cartridge` after each race update: its increments past rider 1's tallies (R-0098)
// and the tutorial bits as the hints end (`$83:CE2C`, `$83:CEB1-CEC5`).
void update_race_loading(FrontEndState& state, std::uint32_t frame);
void update_race_cartridge(FrontEndState& state, const ZoomZooState& race);

// The race returns on `frame` (its result load begins, R-0049): the front end resumes with that
// frame's work, the original's `$80:99A4` after `$83:C8E0`.
void return_from_race(FrontEndState& state, const FrontEndContent& content, std::uint32_t frame,
                      const RaceTimes& times);

} // namespace unirally
