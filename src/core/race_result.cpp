// After a one-player race (R-0057): the race returns (`$80:99A4` after `$83:C8E0`), the menu
// machine is reloaded as at the boot, the one-run result screen is built (`$80:951C`,
// `$80:CE90`) and faded in, and a press leaves it (`$80:C24C`, `$80:C206`). Leaving it updates
// the records (`$80:C786`) and scores the race (`$83:879A`), then PICK TRACK comes again.
#include "cartridge_ram.hpp"
#include "front_end_screens.hpp"

#include <algorithm>
#include <array>
#include <numeric>
#include <stdexcept>
#include <utility>

namespace unirally::front_end_screens {

namespace {

// The race's return, frames from the race's last frame (r, `$80:A09A`, NMI off): the sound
// program's upload takes 74 frames; `$80:D20E` then as at the boot (377-403, from
// `menu_screen_frame`); the text tiles, the palettes, and the result's build (R-0057's
// timeline). `restore_frame` is in front_end_screens.hpp.
constexpr std::uint32_t objects_frame = 100, tiles_frame = 102, palette_low_frame = 103,
                        palette_high_frame = 104;
constexpr unsigned early_palette = 5, early_objects = 88; // $80:A09A
constexpr unsigned badge_tiles_asset = 68, badge_tiles_word = 0x3d80;
constexpr std::size_t badge_tiles_bytes = 0x780;

// The result screen's frames from its first, `$83:94D0`'s wait: the rows, the icons and the
// text, then the fade (`$80:9869`, brightness 2, 4, ..., 14).
constexpr std::uint32_t rows_frame = 2, icons_frame = result_tail_frame, first_fade_frame = 4,
                        fade_frames = 7;
constexpr unsigned first_rider_palette_colour = 0x80, opponent_palette_colour = 0x90;
constexpr unsigned rows_palettes = 0x80;         // `$80:D163`: a row's rider at 0x80, 0x90, ...
constexpr unsigned trophy_palettes_first = 0x22; // assets 0x22, 0x21, 0x20 at 0xD0, 0xE0, 0xF0

// The rows `$80:CE90` sorts: the player, the opponent, the three records, three blanks.
enum class RowKind : std::uint8_t { blank, player, opponent, record_1, record_2, record_3 };
struct Row {
    RowKind kind;
    std::uint16_t time;
};
constexpr std::uint16_t no_row = 0xea62; // sorts after every time
// A total the race's pause menu writes (`$83:F8DA-F90B`): quit after the countdown, restart during
// it (R-0060). `$80:88DD` also tests the opponent's total, which only pad 2's pause writes: not in
// one-player play.
constexpr std::uint16_t quit = 0xea61, restarted = 0xea62;

// The modes whose race has a human on each pad: 2P, VS and a league's pairs.
bool two_human_mode(FrontEndMode mode) {
    return mode == FrontEndMode::league || mode == FrontEndMode::two_player
        || mode == FrontEndMode::versus;
}

// The result's objects (`$80:951C`, `$80:CE90`): the two riders' large marks (entries 30 and 31);
// the row icons (104-108); the new-best markers (96-99); the 1P mark (100, 102) and the 2P mark
// (101, 103), which moves to its row: 24 lines a row from line 0x58.
constexpr std::uint8_t rider_mark_tile = 0xc0, rider_mark_attributes = 0x21,
                       opponent_mark_attributes = 0x23, rider_marks_high = 0xf5;
constexpr std::uint8_t icon_column = 0x78, marker_column = 0xdb, marker_attributes = 0x1b;
constexpr std::uint8_t first_row_line = 0x58, row_lines = 24, player_mark_attributes = 0x11;
constexpr std::uint8_t off_screen_line = 0xef;

// Pads that leave the one-run result: any button on either pad (`$80:C206`).
bool pressed(FrontEndPads pads) {
    return pads.one != 0 || pads.two != 0;
}

std::uint8_t track_of(const FrontEndState& state) {
    return state.tour_menu.track;
}

} // namespace

void restore_menus(FrontEndState& state) { // $83:987D
    const auto& saved = state.saved;
    state.menu = saved.menu;
    state.cycle.delay = saved.cycle.delay;
    state.cycle.phase = saved.cycle.phase;
    state.logo.offset = saved.logo_offset;
    state.slide = saved.slide;
    state.decorations = saved.decorations;
    state.latches = saved.latches;
    state.rider_menu = saved.rider_menu;
    state.tour_menu = saved.tour_menu;
    state.track_menu = saved.track_menu;
    state.now_playing = saved.now_playing;
    state.printer = saved.printer;
    state.arrow.spin = saved.arrow_spin;
}

namespace {

// $80:9A50-9AA4 on the return: a quit (0xEA61, the pause menu's) scores nothing and gives the
// other rider a point and a MEGA x1 trick (its count and points words each one more): the
// player's quit (`$80:9A5B-9A79`) rider 1, and pad 2's quit in a two-human race
// (`$80:9A86-9AA4`, R-0095) the player. A race's totals are not changed; only a stunt event
// reads the scores and tallies.
void apply_quit_scores(RaceTimes& times) {
    const auto give_point = [](std::uint16_t& score, TrickTally& mega_x1) {
        ++score;
        ++mega_x1.shown;
        ++mega_x1.points;
    };
    if (times.player_total == quit) {
        times.player_score = 0;
        give_point(times.opponent_score, times.opponent_tallies[trick_family::mega][0]);
    }
    if (times.opponent_total == quit) {
        times.opponent_score = 0;
        give_point(times.player_score, times.player_tallies[trick_family::mega][0]);
    }
}

// $80:A09A: forced blank, the logo's slide flag cleared, NMI off, the early loads.
void early_loads(FrontEndState& state, const FrontEndContent& content) {
    state.registers.force_blank = true;
    state.logo.raised = false;
    state.cycle.running = false;
    clear_oam_buffer(state);
    load_cgram(state, asset(content, early_palette), 0xe0);
    load_vram(state, asset(content, early_objects), 0x7000);
    set_early_registers(state);
}

// $80:CE90-CF51 and `$80:F082`: the rows sorted by time, a later equal time last.
std::array<Row, 8> sorted_rows(const FrontEndState& state) {
    const auto& records = state.records;
    const auto track = track_of(state);
    const auto& times = state.race_result.times;
    const bool computer = state.now_playing.opponent >= someone;
    std::array<Row, 8> rows{{{RowKind::player, times.player_total},
                             {RowKind::opponent, computer ? no_row : times.opponent_total},
                             {RowKind::record_1, records.record_times[0][track]},
                             {RowKind::record_2, records.record_times[1][track]},
                             {RowKind::record_3, records.record_times[2][track]},
                             {RowKind::blank, no_row},
                             {RowKind::blank, no_row},
                             {RowKind::blank, no_row}}};
    for (std::size_t last = rows.size(); last-- > 0;) {
        std::size_t latest = 0;
        std::uint16_t longest = 0;
        for (std::size_t k = 0; k <= last; ++k)
            if (rows[k].time >= longest) {
                longest = rows[k].time;
                latest = k;
            }
        std::swap(rows[latest], rows[last]);
    }
    return rows;
}

// $80:CF5B-D0E6: each of the first five rows' rider (or holder) and time into `$00B2 + 4n`,
// its colours at 0x80 + 16n; the player's personal best and its markers; the 1P mark.
void print_rows(FrontEndState& state, const FrontEndContent& content,
                std::array<std::uint16_t, 16>& words) {
    auto& records = state.records;
    const auto track = track_of(state);
    const auto rows = sorted_rows(state);
    unsigned printed = 0;
    for (std::size_t k = 0; k < 5; ++k) {
        const auto& row = rows[k];
        std::uint8_t rider{};
        switch (row.kind) {
        case RowKind::blank: continue;
        case RowKind::opponent: {
            state.options_rider = state.now_playing.opponent; // $80:D009-D00F
            // $80:D011-D014: a computer opponent's row (its time 0xEA62, $80:CF43-CF4E, sorted
            // after the records) prints nothing: no rider, best time, markers or colours. The
            // best time below is indexed by `second_rider`: 0 in 1P, but 16 (SOMEONE) in a
            // league against the computer, past the 800 best times (R-0118).
            if (state.now_playing.opponent >= someone) continue;
            rider = state.second_rider;
            auto& best = personal_best(records, rider, track);
            if (row.time < best) {
                best = row.time;
                high_bits(state, 96) &= 0xbb; // entries 97 and 99's size bits
            }
            const auto y = static_cast<std::uint8_t>(first_row_line + row_lines * printed);
            for (const unsigned entry : {97U, 99U, 101U, 103U}) oam_byte(state, entry, 1) = y;
            for (const unsigned entry : {101U, 103U})
                oam_byte(state, entry, 3) =
                    static_cast<std::uint8_t>(player_mark_attributes | (printed * 2));
            break;
        }
        case RowKind::player: {
            rider = state.rider_menu.rider;
            state.options_rider = rider; // $80:CFA3-CFA9
            auto& best = personal_best(records, rider, track);
            if (row.time < best) {
                best = row.time;
                high_bits(state, 96) &= player_best_markers;
            }
            const auto y = static_cast<std::uint8_t>(first_row_line + row_lines * printed);
            for (const unsigned entry : {96U, 98U, 100U, 102U}) oam_byte(state, entry, 1) = y;
            for (const unsigned entry : {100U, 102U})
                oam_byte(state, entry, 3) =
                    static_cast<std::uint8_t>(player_mark_attributes | (printed * 2));
            break;
        }
        default:
            rider = records.record_holders[static_cast<unsigned>(row.kind)
                                           - static_cast<unsigned>(RowKind::record_1)][track];
            break;
        }
        words[printed * 2] = rider;
        words[printed * 2 + 1] = row.time;
        load_cgram(state, asset(content, first_rider_palette + rider),
                   rows_palettes + printed * 16);
        ++printed;
    }
}

// $80:951C-9555 and $80:CE90-CF4E, on the result's first frame.
void start_result(FrontEndState& state, const FrontEndContent& content) {
    start_result_screen(state, content);
    if (state.race_result.times.lap_race) {
        build_lap_result(state, content); // $80:8D6E
        return;
    }
    // The icons beside the rows, entries 104-108, and the new-best markers 96-99 (hidden).
    constexpr std::array<std::uint8_t, 5> icon_rows{0x57, 0x6f, 0x87, 0x9f, 0xb7};
    for (unsigned k = 0; k < icon_rows.size(); ++k) {
        oam_byte(state, 104 + k, 0) = icon_column;
        oam_byte(state, 104 + k, 1) = icon_rows[k];
    }
    high_bits(state, 104) = four_shown;
    high_bits(state, 108) = static_cast<std::uint8_t>(four_hidden & ~hidden_bit(108));
    for (unsigned entry = 96; entry < 100; ++entry) {
        oam_byte(state, entry, 0) = marker_column;
        oam_byte(state, entry, 3) = marker_attributes;
    }
    high_bits(state, 96) = four_hidden;
}

void print_result(FrontEndState& state, const FrontEndContent& content) {
    std::array<std::uint16_t, 16> words{};
    print_rows(state, content, words);
    TextVariables variables;
    variables.word = [&](std::uint16_t address) -> std::uint16_t {
        constexpr std::uint16_t track_word = 0xce, first_row_word = 0xb2;
        if (address == track_word) return track_of(state);
        return words[(address - first_row_word) / 2U];
    };
    variables.track_names = content.track_names;
    variables.rider_names = state.records.rider_names;
    variables.time_words = content.time_words;
    print_text(state.text, state.printer, content.result_text, content.character_table, &variables);
    if (state.now_playing.opponent < someone)
        print_text(state.text, state.printer, content.result_fifth_row, content.character_table,
                   &variables);
    // A computer opponent has no row: its 2P mark goes (`$80:D0EF-D108`); a human's stays, with
    // the fifth row's icon (entry 108) shown (R-0095).
    if (state.now_playing.opponent >= someone) {
        high_bits(state, 108) = four_hidden;
        for (const unsigned entry : {101U, 103U}) oam_byte(state, entry, 1) = off_screen_line;
    }
    high_bits(state, 100) = four_shown;
}

// $80:D113-D13C for a one-run race, then the tail `$80:9579-958F`.
void show_icons(FrontEndState& state, const FrontEndContent& content) {
    if (!state.race_result.times.lap_race) {
        for (unsigned k = 0; k < 3; ++k)
            load_cgram(state, asset(content, trophy_palettes_first - k), 0xd0 + k * 16);
        for (std::size_t k = 0; k < content.result_icons.size(); ++k)
            state.oam_buffer[112 * 4 + k] = content.result_icons[k];
        high_bits(state, 112) = hidden_bit(115);
    }
    load_text(state, state.slide.shown_half); // $80:93A5 to $00AA
    state.decorations.delay = state.decorations.wave_delay = state.decorations.sway = 0;
    step_decorations(state, content);
}

// $80:C236-C245, `$80:9805` and `$80:F4B8`'s first half, on the press's second frame.
void hide_result_objects(FrontEndState& state) {
    high_bits(state, 32) = four_hidden;
    // `$80:C236`: entries 30 and 31 hidden and small. `$80:9805` then parks 0-29 and hides 0-31,
    // but only while `$77:0742` bit 8 is clear, and sets it: the first result after a cold start
    // parks, later one-run results skip it until a lap result's graph (`$80:98CB`) clears the
    // bit. Native always parks: `$80:A09A` has already parked and hidden those entries, so the
    // OAM buffer is the same either way; the bit only goes into the saved image (R-0105).
    state.records.result_objects_parked = true;
    high_bits(state, 28) = static_cast<std::uint8_t>((high_bits(state, 28) & 0x0fU) | 0x50U);
    for (unsigned entry = 0; entry < 30; ++entry)
        oam_byte(state, entry, 0) = oam_byte(state, entry, 1) = 1;
    for (unsigned entry = 0; entry < 32; entry += 4) high_bits(state, entry) = four_hidden;
    for (const unsigned group : {96U, 100U, 104U, 108U, 112U, 120U})
        high_bits(state, group) = four_hidden;
}

// $80:C9D7: a time into the track's top three, shorter strictly first; true when it is placed
// (and the original then recomputes the checksums, `$83:90F4`).
bool insert_record(OnePlayerRecords& records, unsigned track, std::uint16_t time,
                   std::uint8_t holder) {
    auto& times = records.record_times;
    auto& holders = records.record_holders;
    for (unsigned place = 0; place < 3; ++place) {
        if (time >= times[place][track]) continue;
        for (unsigned later = 2; later > place; --later) {
            times[later][track] = times[later - 1][track];
            holders[later][track] = holders[later - 1][track];
        }
        times[place][track] = time;
        holders[place][track] = holder;
        return true;
    }
    return false;
}

// $80:8CCB: a stunt event's score into the track's top three, higher strictly first; true when it
// is placed (and the original then recomputes the checksums).
bool insert_stunt_record(OnePlayerRecords& records, unsigned track, std::uint16_t score,
                         std::uint8_t holder) {
    auto& scores = records.record_times;
    auto& holders = records.record_holders;
    for (unsigned place = 0; place < 3; ++place) {
        if (score <= scores[place][track]) continue;
        for (unsigned later = 2; later > place; --later) {
            scores[later][track] = scores[later - 1][track];
            holders[later][track] = holders[later - 1][track];
        }
        scores[place][track] = score;
        holders[place][track] = holder;
        return true;
    }
    return false;
}

// $80:C948-C9D6, a stunt event's statistics: races for both riders (`$80:CA74`, `$80:CAAA`), a win
// for the higher score, both on a tie (`$80:CA83`, `$80:CAC5`), the scores added to the stunt
// points (`$80:C984`, `$80:C9AB`) and a score that is not 0 into the records, the winner's
// first. A computer opponent keeps none of them. The checksums (`$80:C97E`) run on every exit; a
// placed score's own run them again, and the scoring comes a frame later (R-0067).
void update_stunt_records(FrontEndState& state) {
    auto& records = state.records;
    const auto rider = state.rider_menu.rider, opponent = state.now_playing.opponent;
    const bool rider_opponent = opponent < records.statistics.size();
    const auto& times = state.race_result.times;
    const auto player = times.player_score, other = times.opponent_score;
    constexpr std::size_t races = 0, wins = 1, stunt_points = 3;
    const auto track = track_of(state);
    std::uint8_t placed = 0;
    const auto add_points = [&](std::uint8_t who, std::uint16_t score) {
        auto& points = records.statistics[who][stunt_points];
        points = static_cast<std::uint16_t>(points + score);
        if (score != 0 && insert_stunt_record(records, track, score, who)) ++placed;
    };
    const auto add_player = [&] { add_points(rider, player); };
    const auto add_opponent = [&] {
        if (rider_opponent) add_points(opponent, other);
    };
    ++records.statistics[rider][races];
    if (rider_opponent) ++records.statistics[opponent][races];
    if (player >= other) {
        ++records.statistics[rider][wins];
        ++records.player_wins;
    }
    if (player <= other && rider_opponent) {
        ++records.statistics[opponent][wins];
        ++records.opponent_wins;
    }
    if (player < other) {
        add_opponent();
        add_player();
    } else {
        add_player();
        add_opponent();
    }
    state.race_result.records_placed = placed;
}

// $80:C786: races and wins by rider, and the times into the records: for a one-run race
// (`$80:C7C4`) the totals, for a lap race (`$80:C868`) the best laps; a win is still the lower
// total. A computer opponent (16 and up) keeps no counts and no records (`$80:CAAA`, `$80:C82F`).
void update_records(FrontEndState& state) {
    // $80:C789-C7A1: the riders' statistics offsets, 8 x `$77:0748` and 8 x `$77:0749`, kept in
    // `$77:073E` and `$0740` (R-0111).
    constexpr unsigned statistics_bytes = 8;
    for (const auto& [at, rider_byte] :
         {std::pair{0x073eU, 0x0748U}, std::pair{0x0740U, 0x0749U}}) {
        const unsigned offset = statistics_bytes * state.cartridge.at(rider_byte);
        state.cartridge.at(at) = static_cast<std::uint8_t>(offset);
        state.cartridge.at(at + 1) = static_cast<std::uint8_t>(offset >> 8U);
    }
    if (state.race_result.times.stunt_event) {
        update_stunt_records(state); // $80:C948
        return;
    }
    auto& records = state.records;
    const auto rider = state.rider_menu.rider, opponent = state.now_playing.opponent;
    const bool rider_opponent = opponent < records.statistics.size();
    const auto& times = state.race_result.times;
    const auto player = times.player_total, other = times.opponent_total;
    // A lap race's records take the best laps (`$80:C868`), a one-run race's the totals.
    const auto player_record = times.lap_race ? record_lap(times.player_laps) : player;
    const auto other_record = times.lap_race ? record_lap(times.opponent_laps) : other;
    constexpr std::size_t races = 0, wins = 1, no_time_losses = 2;
    const auto track = track_of(state);
    // A time goes into the records unless it is no time, which counts a loss without one.
    std::uint8_t placed = 0;
    const auto insert = [&](std::uint16_t time, std::uint8_t who) {
        if (insert_record(records, track, time, who)) ++placed;
    };
    const auto record = [&](std::uint8_t who, std::uint16_t time) {
        if (time >= no_time)
            ++records.statistics[who][no_time_losses];
        else
            insert(time, who);
    };
    ++records.statistics[rider][races]; // $80:CA74
    if (rider_opponent) ++records.statistics[opponent][races];
    if (player <= other) { // $80:CA83: a win or a tie
        ++records.statistics[rider][wins];
        ++records.player_wins;
    }
    if (player >= other && rider_opponent) { // $80:CAC5
        ++records.statistics[opponent][wins];
        ++records.opponent_wins;
    }
    if (player < other) {
        insert(player_record, rider);                       // $80:C81C, $80:C902
        if (rider_opponent) record(opponent, other_record); // $80:C82F, $80:C913
    } else if (player > other) {
        if (rider_opponent) insert(other_record, opponent); // $80:C850
        record(rider, player_record);                       // $80:C800, $80:C8E8
    } else {                                                // $80:C7EE, $80:C8D0
        insert(player_record, rider);
        if (rider_opponent) insert(other_record, opponent);
    }
    // A placed time's checksums run `$80:C786` past its frame's end, so the scoring waits a frame
    // more (R-0060).
    state.race_result.records_placed = placed;
}

// $83:9229-92CB, a VS result's counts (`$80:C04A`, before the statistics; R-0095): a race for
// both riders, then a win and a win today for the winner: in a race the lower total, in a stunt
// event the higher score, and for both riders on a tie. The riders are `$77:0748` and `$77:0749`
// & 15.
void count_versus_result(FrontEndState& state) {
    auto& records = state.records;
    constexpr unsigned rider_bits = 0x0f;
    const unsigned rider = state.rider_menu.rider & rider_bits;
    const unsigned opponent = state.now_playing.opponent & rider_bits;
    ++records.versus_races[rider];
    ++records.versus_races[opponent];
    const auto& times = state.race_result.times;
    const auto win = [&](unsigned who) { // $83:92B0
        ++records.versus_today[who];
        ++records.versus_wins[who];
    };
    // $83:925E-9276, unsigned compares.
    const bool stunt = times.stunt_event;
    const bool tie = stunt ? times.player_score == times.opponent_score
                           : times.player_total == times.opponent_total;
    const bool player_ahead = stunt ? times.player_score > times.opponent_score
                                    : times.player_total < times.opponent_total;
    if (player_ahead || tie) win(rider);
    if (!player_ahead) win(opponent);
}

// $83:88D3-88DD and `$83:88E1-88F6`, the win test by race mode: a race is won with a total
// strictly under the opponent's (a tie is a loss), a stunt event with a score at least the
// qualifying score (`$83:9EEB`).
bool race_won(const FrontEndState& state, const FrontEndContent& content) {
    const auto& times = state.race_result.times;
    if (!times.stunt_event) return times.player_total < times.opponent_total;
    return times.player_score >= tour_qualifying_score(state, content);
}

// $83:879A on its pad read (`$80:D1E8`, the exit's third frame): pad 1 exactly Select + X + R
// forces the tour's completion (`$83:87B6`); otherwise a win marks the track done, and the tour's
// fifth done track completes it; a loss sets `$77:0742` bit 12. The completion test adds the
// tour's five done bytes in 8 bits and needs 5 (`$83:8805-8813`), which is "all five done" for
// the 0 and 1 the game writes (R-0065).
void score_race(FrontEndState& state, const FrontEndContent& content, FrontEndPads pads) {
    constexpr std::uint16_t forced_completion = 0x2050;
    if (pads.one == forced_completion) {
        complete_tour(state);
        return;
    }
    auto& records = state.records;
    if (!race_won(state, content)) {
        records.race_lost = true;
        return;
    }
    const auto track = track_of(state);
    constexpr unsigned track_bits = 0x3f; // $83:9EC8
    records.tracks_done[track & track_bits] = 1;
    const auto first = track / tracks_per_tour * tracks_per_tour;
    const auto done = std::accumulate(
        records.tracks_done.begin() + first, records.tracks_done.begin() + first + tracks_per_tour,
        std::uint8_t{0},
        [](std::uint8_t sum, std::uint8_t flag) { return static_cast<std::uint8_t>(sum + flag); });
    if (done >= tracks_per_tour) complete_tour(state);
}

// $80:98B3 on the lap result's last fade frame: `$0089` = 3, then the graph's first pass.
void start_lap_graph(FrontEndState& state, const FrontEndContent& content) {
    state.records.result_objects_parked = false; // $80:98CB-98D2 clears `$77:0742` bit 8
    state.decorations.delay = 3;
    step_decorations(state, content);
    step_lap_graph(state);
}

// $80:98C9-997B: the lap graph until a press on pad 1 (`$80:B6D3`); then `$80:9805` (the graph
// cleared bit 8, so it parks) and `$80:F4B8`. `hide_result_objects` also makes `$80:C236`'s
// writes, which the lap result does not, but `$80:9805`'s cover them: the OAM buffer is the same.
void lap_graph_frame(FrontEndState& state, const FrontEndContent& content, FrontEndPads pads) {
    if (any_button_pressed(pads)) {
        hide_result_objects(state);
        state.screen = FrontEndScreen::race_result_exit;
        return;
    }
    step_decorations(state, content);
    step_lap_graph(state);
}

} // namespace

// $80:951C-955A: the part of the result's first frame every race mode shares.
void start_result_screen(FrontEndState& state, const FrontEndContent& content) {
    load_vram(state, content.medal_tiles, swapped_object_tiles_word); // $83:94D0
    load_cgram(state, asset(content, first_rider_palette + state.rider_menu.rider),
               first_rider_palette_colour);
    load_cgram(state, asset(content, first_rider_palette + state.now_playing.opponent),
               opponent_palette_colour);
    for (const unsigned entry : {30U, 31U}) oam_byte(state, entry, 2) = rider_mark_tile;
    oam_byte(state, 30, 3) = rider_mark_attributes;
    oam_byte(state, 31, 3) = opponent_mark_attributes;
    high_bits(state, 28) = rider_marks_high;
    raise_logo(state);
    state.text.words.fill(cleared_text);
}

std::uint8_t best_medal(const FrontEndState& state) {
    return static_cast<std::uint8_t>(
        state.records.medals[state.tour_menu.tour * 16U + state.rider_menu.rider] & 3U);
}

std::uint16_t tour_qualifying_score(const FrontEndState& state, const FrontEndContent& content) {
    return stunt_qualifying_score(content.qualifying_scores, ClassicRaceTrack{track_of(state)},
                                  best_medal(state));
}

void store_track_words(FrontEndState& state, const FrontEndContent& content) {
    auto& cartridge = state.cartridge;
    const auto track = state.tour_menu.track;
    cartridge.at(0x074a) = track; // a word: `$074B` 0 until the race mode below
    if (track < content.track_types.size()) {
        cartridge.at(0x0744) = content.track_types[track];
        cartridge.at(0x0745) = 0;
    }
    const auto place = static_cast<std::uint8_t>(track % tracks_per_tour);
    cartridge.at(0x074c) = place;
    constexpr std::uint8_t places_with_own_mode = 3;
    cartridge.at(0x074b) = place < places_with_own_mode
                             ? place
                             : static_cast<std::uint8_t>(place - places_with_own_mode);
}

void store_race_setup(FrontEndState& state, const FrontEndContent& content, std::uint8_t rider,
                      std::uint8_t second) {
    state.cartridge.at(0x074d) = state.cartridge.at(0x074e) = 0xff; // $80:99A7-99AA
    store_race_words(state, content, rider, second);
}

void store_race_words(FrontEndState& state, const FrontEndContent& content, std::uint8_t rider,
                      std::uint8_t second) {
    auto& cartridge = state.cartridge;
    const auto store_word = [&cartridge](std::size_t at, unsigned value) {
        cartridge.at(at) = static_cast<std::uint8_t>(value);
        cartridge.at(at + 1) = static_cast<std::uint8_t>(value >> 8U);
    };
    // $80:99C2-99C6: the option word, saved for the race's return.
    const auto image = cartridge_image(state);
    const unsigned option_word = image[0x0742] | static_cast<unsigned>(image[0x0743]) << 8U;
    store_word(0x106b, option_word);
    // $80:99CA-99E4: both riders' seventeen race words cleared.
    constexpr std::size_t race_word_bytes = 34;
    std::fill_n(cartridge.begin() + 0x0755, race_word_bytes, std::uint8_t{0});
    std::fill_n(cartridge.begin() + 0x07bf, race_word_bytes, std::uint8_t{0});
    // $80:99E8-99F1: the qualifying score by `$017D`'s best medal on the track's tour (`$017D` is
    // a rider here, below 16). A pack without the scores (older than v17) leaves the word.
    const ClassicRaceTrack track{state.tour_menu.track};
    const auto medal = state.records.medals.at(track.index / tracks_per_tour * 16U + rider) & 3U;
    if (!content.qualifying_scores.empty())
        store_word(0x0753, stunt_qualifying_score(content.qualifying_scores, track,
                                                  static_cast<std::uint8_t>(medal)));
    cartridge.at(0x0748) = rider;  // $80:99F7-99FA
    cartridge.at(0x0749) = second; // $80:99FE-9A01
    // $80:9A05-9A1D: the race's mode, VS and two views from the option word, 2 in the demo.
    const bool demo = cartridge.at(one_player_mode) == static_cast<std::uint8_t>(SavedMode::demo);
    cartridge.at(0x0750) = static_cast<std::uint8_t>((option_word & 0x0cU) | (demo ? 2U : 0U));
    cartridge.at(0x074a) = state.tour_menu.track; // $80:9A21-9A23, `$00CE`
}

void store_demo_race_setup(FrontEndState& state) {
    auto& cartridge = state.cartridge;
    const bool split = state.demo_split_race;
    state.records.demo_split = split ? 1 : 0;
    constexpr std::uint8_t two_views = 0x08;
    auto& mode = cartridge.at(0x0750);
    mode = static_cast<std::uint8_t>(split ? mode | two_views : mode & ~two_views);
    cartridge.at(0x0748) = state.rider_menu.rider;
    if (split) cartridge.at(0x0749) = state.now_playing.opponent;
}

void raise_logo(FrontEndState& state) { // $80:F53F
    state.logo.raised = true;
    state.logo.offset = 0x52;
    state.registers.bg[0].vofs = 0x52;
}

void wait_for_result_press(FrontEndState& state, const FrontEndContent& content,
                           FrontEndPads pads) {
    auto& result = state.race_result;
    step_decorations(state, content);
    if (!result.released) { // $80:C24C
        result.released = !pressed(pads);
        if (result.released) state.decorations.delay = 3; // $80:98B3
        return;
    }
    const bool press = pressed(pads); // $80:C206: a press on two frames running
    if (!result.press_seen || !press) {
        result.press_seen = press;
        return;
    }
    hide_result_objects(state);
    state.screen = FrontEndScreen::race_result_exit;
}

void race_return_frame(FrontEndState& state, const FrontEndContent& content) {
    // $80:A0F7: the race's sound program gives way to the title's again (R-0076).
    constexpr std::uint32_t sound_upload_frame = 4;
    if (state.script_frame == sound_upload_frame)
        state.sound_cues.push_back(audio_load(AudioSessionLoad::title_return));
    restore_menus_after_race(state, content);
}

void restore_menus_after_race(FrontEndState& state, const FrontEndContent& content) {
    switch (state.script_frame) {
    case menu_screen_frame: load_main_menu_screen(state, content); return;
    case objects_frame: lay_out_menu_objects(state); return;
    case restore_frame:
        copy_oam(state); // $80:D372; NMI on (`$80:D377`)
        state.cycle.running = true;
        restore_menus(state);
        send_arrow_off(state);
        return;
    case tiles_frame: {
        copy_oam(state);
        const auto tiles = asset(content, badge_tiles_asset);
        load_vram(state, tiles.last(badge_tiles_bytes), badge_tiles_word); // $80:A82B
        return;
    }
    case palette_low_frame:
        copy_oam(state);
        load_cgram(state, asset(content, base_palette_low), 0);
        return;
    case palette_high_frame:
        copy_oam(state);
        load_cgram(state, asset(content, base_palette_high), 0x40);
        // $83:89BA: the text halves and BG2's offsets back to the start. `$80:9AAC` restores
        // `$77:0742`, whose bit 1 (the logo held up, `$80:F53F`) was set before the race.
        state.slide.hidden_half = 0x1400;
        state.slide.shown_half = 0x1000;
        state.slide.scroll = 0;
        state.registers.bg[1].hofs = state.registers.bg[1].vofs = 0;
        state.logo.raised = true;
        // $80:88DD: a restart from the race's pause menu (0xEA62) skips the result, whichever
        // human's total holds it (R-0079; a computer opponent's is never the pause menu's).
        if (state.race_result.times.player_total == restarted
            || (two_human_mode(state.mode)
                && state.race_result.times.opponent_total == restarted)) {
            state.text.words.fill(cleared_text); // $80:88F8
            state.screen = FrontEndScreen::race_restart;
            return;
        }
        apply_quit_scores(state.race_result.times);
        if (state.mode == FrontEndMode::league) {
            restore_league_pair(state);
            record_league_result(state);
        }
        state.screen = state.race_result.times.stunt_event ? FrontEndScreen::stunt_result
                                                           : FrontEndScreen::race_result;
        return;
    default: return; // the sound program's upload and `$80:D20E`'s frames
    }
}

void race_restart_frame(FrontEndState& state, const FrontEndContent& content) {
    const auto frame = state.script_frame;
    if (frame == 1) { // $80:8903-890A: the logo up, the blank text shown
        state.logo.raised = true;
        state.logo.offset = 0x52;
        state.registers.bg[0].vofs = 0x52;
        load_text(state, state.slide.shown_half);
        return;
    }
    copy_oam(state); // $80:9869: seven frames, brightness 2 to 14
    constexpr std::uint32_t last_fade_frame = 8;
    state.registers.brightness = static_cast<std::uint8_t>(2 * (frame - 1));
    state.registers.force_blank = false;
    // Each handler loops back to its own NOW PLAYING: 1P `$80:BC36-BC45`, 2P `$80:BD5D`, VS
    // `$80:BFE0`, with its mode, pairing and flags as they were (R-0084).
    if (frame == last_fade_frame) enter_now_playing(state, content);
}

void race_result_frame(FrontEndState& state, const FrontEndContent& content, FrontEndPads pads) {
    auto& result = state.race_result;
    const auto frame = state.script_frame;
    if (frame == 1) {
        start_result(state, content);
        return;
    }
    if (frame == rows_frame) {
        if (result.times.lap_race)
            print_lap_result(state, content);
        else
            print_result(state, content);
        if (result.times.lap_race) store_league_race_totals(state); // every mode (R-0111)
        return;
    }
    if (frame == icons_frame) {
        show_icons(state, content);
        if (!result.times.lap_race) store_league_race_totals(state);
        return;
    }
    copy_oam(state);
    const auto last_fade_frame = first_fade_frame + fade_frames - 1;
    if (frame <= last_fade_frame) {
        state.registers.brightness = static_cast<std::uint8_t>(2 * (frame - first_fade_frame + 1));
        state.registers.force_blank = false;
        if (frame == last_fade_frame) {
            if (result.times.lap_race) start_lap_graph(state, content);
            play_menu_sound(state, MenuSound::result); // $80:9596
        }
        return;
    }
    if (result.times.lap_race)
        lap_graph_frame(state, content, pads);
    else
        wait_for_result_press(state, content, pads);
}

void race_result_exit_frame(FrontEndState& state, const FrontEndContent& content,
                            FrontEndPads pads) {
    constexpr unsigned menu_text_palette = 28;
    const auto frame = state.script_frame;
    const auto scoring = result_scoring_frame(state);
    if (frame == 1) { // $80:F4B8's wait, then `$80:C786` and `$77:1073`
        copy_oam(state);
        load_object_palette(state, content);
        load_cgram(state, asset(content, menu_text_palette), 0xd0);
        state.registers.obsel = 0x63;
        if (state.mode == FrontEndMode::versus && versus_tie(state.race_result.times)) {
            enter_vs_rematch(state, content);
            return;
        }
        if (state.mode == FrontEndMode::versus) count_versus_result(state);
        update_records(state);
        if (state.mode == FrontEndMode::league) time_league_exit(state);
        if (state.mode == FrontEndMode::one_player) state.records.tries = 3;
    }
    // VS CHAMPIONS (`$80:F8E7`, from $80:C051) starts in the frame the records end, and 2P's
    // continuation (`$80:ADE3`, from $80:BD98) prints after that frame's wait (R-0095).
    if (frame + 1 == result_scoring_frame(state)) {
        // $83:879B-879E: the 1P scoring's rider word goes in before its frame wait (`$83:A923`).
        if (state.mode == FrontEndMode::one_player) state.options_rider = state.rider_menu.rider;
        if (state.mode == FrontEndMode::versus) {
            enter_vs_champions(state, content);
            return;
        }
        if (state.mode == FrontEndMode::two_player) {
            enter_local_continue(state);
            return;
        }
    }
    // $80:AF54 counts the pair once the records' checksum runs are done (R-0098: `tours-a` 11465
    // after two record placings, 22585 after a stunt event with none; R-0102).
    if (frame == state.race_result.league_count_frame && state.mode == FrontEndMode::league)
        count_league_pair(state);
    if (frame == 1) return;
    if (frame < scoring) return; // `$80:C786`'s overrun: no wait, no OAM copy
    copy_oam(state);
    if (state.mode != FrontEndMode::one_player) {
        if (frame == scoring) {
            if (state.mode == FrontEndMode::league) finish_league_pair(state, content);
        }
        return;
    }
    if (frame == scoring) { // $83:879A after `$83:A923`'s wait: `$80:D1E8` (the pads), the scoring
        score_race(state, content, pads);
        return;
    }
    if (frame == scoring + 1) { // $80:A858, twice
        load_cgram(state, asset(content, base_palette_low), 0);
        return;
    }
    load_cgram(state, asset(content, base_palette_high), 0x40);
    enter_track_menu(state, state.track_menu.returning);
}

void begin_race_return(FrontEndState& state, const FrontEndContent& content, std::uint32_t frame,
                       const RaceTimes& times) {
    if (state.screen != FrontEndScreen::race)
        throw std::logic_error("the front end is not waiting for a race");
    state.frame = frame;
    start_race_return(state, content, times);
    ++state.frame;
}

// $83:CE2C sets the rider's bit when the race's hints end. $83:CEB1-CEC5 sets rider 1's bit
// while its hints are off, outside the demo, in every two-human race; MIKE's bit `$12E9` stays 0
// (R-0082).
void set_tutorial_bits(FrontEndState& state, bool hints_over, bool opponent_hints_over) {
    auto& bits = state.records.tutorial_bits;
    if (hints_over) bits = static_cast<std::uint16_t>(bits | (1U << state.rider_menu.rider));
    if (two_human_mode(state.mode) && state.second_rider != 0 && state.second_rider < 16
        && opponent_hints_over)
        bits = static_cast<std::uint16_t>(bits | (1U << state.second_rider));
}

void start_race_return(FrontEndState& state, const FrontEndContent& content,
                       const RaceTimes& times) {
    state.mode_chosen = false;
    state.race_result = {};
    state.race_result.times = times;
    set_tutorial_bits(state, times.tutorial_hints_over, times.opponent_tutorial_hints_over);
    state.screen = FrontEndScreen::race_return;
    state.script_frame = 0;
    early_loads(state, content);
}

void begin_menu_restore(FrontEndState& state, const FrontEndContent& content) {
    early_loads(state, content);
}

} // namespace unirally::front_end_screens

namespace unirally {

void update_race_loading(FrontEndState& state, std::uint32_t frame) {
    // The choice was the frame before the front end's next (`state.frame`); the race's sound load
    // `race_sound_load_offset` frames later stores the counter `choose_race_song` advanced.
    const auto offset = race_sound_load_offset(ClassicRaceTrack{state.tour_menu.track});
    if (offset != 0 && frame + 1U == state.frame + offset)
        state.records.race_song_counter = state.race_song;
}

void update_race_cartridge(FrontEndState& state, const ZoomZooState& race) {
    add_race_cartridge_increments(state, race.cartridge_increments);
    if (state.mode == FrontEndMode::demo) return;
    // A race that runs without its loading frames (the app without audio) counts its song by its
    // first update.
    state.records.race_song_counter = state.race_song;
    const auto times = race_times(race);
    front_end_screens::set_tutorial_bits(state, times.tutorial_hints_over,
                                         times.opponent_tutorial_hints_over);
}

void return_from_race(FrontEndState& state, const FrontEndContent& content, std::uint32_t frame,
                      const RaceTimes& times) {
    front_end_screens::begin_race_return(state, content, frame, times);
}

ClassicRaceScenario one_player_race_scenario(const FrontEndState& state) {
    const auto rider = state.rider_menu.rider;
    auto scenario = classic_race_scenario(ClassicRaceTrack{state.tour_menu.track},
                                          {rider, state.now_playing.opponent},
                                          ((state.records.tutorial_bits >> rider) & 1U) == 0);
    // A stunt event's qualifying score, by the rider's best medal on the tour ($80:99ED).
    scenario.best_medal = front_end_screens::best_medal(state);
    scenario.hunter_tour = scenario.hunter_tour || hunter_races_running(state);
    return scenario;
}

ClassicRaceScenario local_race_scenario(const FrontEndState& state) {
    const auto rider = state.rider_menu.rider, second = state.second_rider;
    auto scenario =
        classic_local_race_scenario(ClassicRaceTrack{state.tour_menu.track}, {rider, second},
                                    ((state.records.tutorial_bits >> rider) & 1U) == 0,
                                    ((state.records.tutorial_bits >> second) & 1U) == 0);
    // $80:99E8-99F1: the stunt event's qualifying score by the first rider's medal on the tour
    // (`$83:9EEB`), in every mode (R-0098: HUNTER's medals are 2 in a cold image).
    scenario.best_medal = front_end_screens::best_medal(state);
    scenario.versus = state.mode == FrontEndMode::versus;
    return scenario;
}

// A count of frames moved by a signed shift.
static std::uint32_t shifted(std::uint32_t frames, std::int32_t shift) {
    return static_cast<std::uint32_t>(static_cast<std::int64_t>(frames) + shift);
}

// Nine tours of five tracks: every track the one-player menus reach.
constexpr std::size_t classic_race_tracks =
    (front_end_screens::hunter + 1U) * front_end_screens::tracks_per_tour;
// R-0077: the race's sound loading on the menus' path, measured on six races of every track
// from NOW PLAYING (`six-quits[-tN]`): frames from the choice frame (the fade's last) to the
// race sound session's first FF request (`$83:CA72`'s `JSL $82:807E`), indexed by track.
constexpr std::array<std::uint8_t, classic_race_tracks> race_sound_load_offsets{
    42,  90, 49, 117, 97, 90,  88, 50, 110, 73, 131, 81, 57, 90, 55,
    102, 96, 44, 85,  94, 73,  81, 44, 84,  80, 93,  83, 58, 94, 68,
    89,  95, 48, 87,  71, 110, 66, 47, 82,  94, 142, 69, 77, 91, 71,
};
// The frames from that request to the race's first update, by track and song counter. The
// session uploads the driver, the tables, the song and the samples in one piece of CPU work, and
// the race's first update follows in the frame after its polls (two frames after, when they run
// late in theirs), so the song's length, the request's place in its frame and the upload's own
// variation decide it; counters 0 and 3 both play resource 64.
constexpr std::array<std::array<std::uint8_t, race_song_count>, classic_race_tracks>
    race_sound_upload_frame_table{{
        {79, 80, 79, 79, 81, 79}, {79, 80, 79, 79, 81, 79}, {79, 80, 79, 79, 80, 79},
        {79, 80, 79, 79, 81, 79}, {80, 81, 80, 80, 81, 79}, {80, 81, 80, 80, 81, 79},
        {79, 80, 79, 79, 80, 79}, {79, 80, 79, 79, 80, 79}, {80, 81, 79, 80, 81, 79},
        {80, 81, 79, 80, 81, 79}, {79, 80, 79, 79, 80, 79}, {80, 81, 80, 80, 81, 79},
        {79, 80, 79, 79, 80, 79}, {80, 81, 80, 80, 81, 79}, {80, 80, 79, 80, 81, 79},
        {80, 81, 80, 80, 81, 79}, {79, 80, 79, 79, 80, 79}, {79, 80, 79, 79, 80, 79},
        {80, 80, 79, 80, 81, 79}, {79, 80, 79, 80, 81, 79}, {80, 81, 79, 80, 81, 79},
        {79, 80, 79, 79, 80, 78}, {80, 81, 80, 80, 81, 79}, {80, 81, 80, 80, 81, 79},
        {80, 81, 80, 80, 81, 79}, {80, 80, 79, 79, 81, 79}, {79, 80, 79, 79, 81, 79},
        {80, 81, 80, 80, 81, 79}, {80, 81, 80, 80, 81, 79}, {79, 80, 79, 79, 80, 78},
        {79, 80, 79, 79, 80, 79}, {80, 81, 80, 80, 81, 79}, {79, 80, 79, 79, 80, 79},
        {79, 80, 79, 79, 80, 79}, {79, 80, 79, 79, 80, 79}, {80, 81, 79, 80, 81, 79},
        {80, 81, 80, 80, 81, 79}, {79, 80, 79, 79, 80, 79}, {80, 81, 80, 80, 81, 79},
        {80, 81, 80, 80, 81, 79}, {80, 81, 80, 80, 81, 79}, {80, 80, 79, 80, 81, 79},
        {80, 81, 80, 80, 81, 79}, {80, 80, 79, 80, 81, 79}, {80, 81, 79, 80, 81, 79},
    }};
// The frames the start's countdown cue (`$82:D84A`) runs before the request.
constexpr std::array<std::uint8_t, classic_race_tracks> race_start_cue_leads{
    6, 6, 6, 6, 5, 5, 6, 6, 6, 6, 6, 5, 6, 5, 6, 5, 6, 6, 6, 6, 6, 6, 5,
    5, 5, 6, 6, 5, 5, 6, 6, 5, 6, 6, 6, 6, 5, 6, 5, 5, 5, 6, 5, 6, 6,
};
std::uint32_t race_sound_load_offset(ClassicRaceTrack track) {
    return track.index < race_sound_load_offsets.size() ? race_sound_load_offsets[track.index] : 0;
}
std::uint32_t race_sound_upload_frames(ClassicRaceTrack track, std::uint8_t song_counter) {
    if (track.index >= race_sound_upload_frame_table.size()) return 0;
    return race_sound_upload_frame_table[track.index][song_counter % race_song_count];
}
std::uint32_t race_loading_frames(ClassicRaceTrack track, std::uint8_t song_counter) {
    const auto offset = race_sound_load_offset(track);
    if (offset == 0) return 0;
    return offset + race_sound_upload_frames(track, song_counter) - 1;
}
RaceSoundLoadTiming race_sound_load_timing(ClassicRaceTrack track, std::uint8_t song_counter) {
    if (track.index >= race_start_cue_leads.size()) return {};
    return {race_sound_upload_frames(track, song_counter), race_start_cue_leads[track.index]};
}
// The races' loading before the song table (R-0057, R-0058, R-0071, R-0073), measured on their
// own paths: DRAGSTER's and ZOOM ZOO's are the song-62 values, the others the songs their captures
// played. Only a caller without the menus' song counter takes them.
std::uint32_t race_loading_frames(ClassicRaceTrack track) {
    if (track == ClassicRaceTrack::Dragster) return 121;
    if (track == ClassicRaceTrack::ZoomZoo) return 169;
    if (track.index == 2) return 127; // CRAWLER STUNT loading, R-0073 three-event capture.
    // R-0073 organic-full-tour-turnaround: DUELLER's gap ends at 23603, with one
    // additional idle NMI before fade 1 at 23605. GOING UP starts fade 1 at 30060.
    if (track.index == 3) return 197;
    if (track.index == 4) return 175;
    return 0;
}
// $83:CA08-CA1E on the race's sound load: the cartridge counter advances modulo 6 and names
// the song. Native names the song when the race begins, 42 to 142 frames before the original's
// load, and stores the counter on the load (`update_race_loading`, R-0111); nothing reads the
// counter in between (R-0077). A race that returns first (none in the corpus) stores it then.
void choose_race_song(FrontEndState& state) {
    state.race_song =
        static_cast<std::uint8_t>((state.records.race_song_counter + 1U) % race_song_count);
    state.race_start_shift = 0;
}

std::uint32_t race_loading_frames(const FrontEndState& state) {
    const auto track = ClassicRaceTrack{state.tour_menu.track};
    // Every race from the menus loads by its song (R-0077), the two-human and league races too:
    // the table gives R-0071's and R-0073's measured lengths at the counts their races ran with
    // (DRAGSTER's 121 at 1, ZOOM ZOO's 169 at 1 and 168 after a first race, BOWL's 127 at 3), and
    // R-0095's two-human restart (DRAGSTER at 2: 120) and BOWL first (128).
    switch (state.mode) {
    case FrontEndMode::one_player:
    case FrontEndMode::two_player:
    case FrontEndMode::versus:
    case FrontEndMode::league: {
        const auto measured = race_loading_frames(track, state.race_song);
        return measured ? shifted(measured, state.race_start_shift) : 0;
    }
    default: return race_loading_frames(track);
    }
}

RaceSoundLoadTiming race_sound_load_timing(const FrontEndState& state) {
    auto timing = race_sound_load_timing(ClassicRaceTrack{state.tour_menu.track}, state.race_song);
    if (timing.upload_frames)
        timing.upload_frames = shifted(timing.upload_frames, state.race_start_shift);
    return timing;
}

std::uint32_t race_initialization_frame(const FrontEndState& state) {
    const auto loading = race_loading_frames(state);
    return loading ? state.frame - 1U + loading : 0U;
}

RaceTimes race_times(const ZoomZooState& race) {
    const auto& times = race.race;
    RaceTimes result{times.total_times[0], times.total_times[1],
                     classic_race_scenario(race.track).tour_race};
    if (result.lap_race) {
        result.player_laps = times.lap_times[0];
        result.opponent_laps = times.lap_times[1];
    }
    if (race.league_statistics.enabled) {
        for (unsigned rider = 0; rider < 2; ++rider)
            for (const auto count : race.league_statistics.tricks[rider])
                result.league_tricks[rider] =
                    static_cast<std::uint16_t>(result.league_tricks[rider] + count);
        result.league_wipeouts = race.league_statistics.wipeouts;
    }
    result.tutorial_hints_over = race.player_announcements.hints_active == 0;
    result.opponent_tutorial_hints_over = !race.opponent_hints.active;
    // A stunt event's scores ($77:07BB, $77:0825) and both riders' tallies (R-0066, R-0095).
    result.stunt_event = classic_race_scenario(race.track).stunt_event;
    if (result.stunt_event) {
        result.player_score = race.player_announcements.queue.feature_total;
        result.opponent_score = race.movement.rewards.feature_total;
        result.player_tallies = race.stunt.tallies;
        result.opponent_tallies = race.stunt.opponent_tallies;
    }
    return result;
}

std::optional<RaceTimes> update_race_for_menus(ZoomZooState& race, const ControllerButtons& buttons,
                                               const ZoomZooContent& content) {
    return update_race_for_menus(race, buttons, {}, content);
}

std::optional<RaceTimes> update_race_for_menus(ZoomZooState& race, const ControllerButtons& first,
                                               const ControllerButtons& second,
                                               const ZoomZooContent& content) {
    constexpr std::uint16_t quit = 0xea61, restart = 0xea62;
    auto next = race;
    update_zoom_zoo(next, first, second, content);
    // `restart_zoom_zoo` from the pause menu: a paused race whose count of paused updates, which
    // only a restart clears, is back to 0.
    if (race.pause.suspended_updates != 0 && next.pause.suspended_updates == 0) {
        auto times = race_times(race);
        // $83:F8D5-F8EB: the pad whose Start confirmed: pad 1's if it holds it, else pad 2's.
        auto& total = race.split_screen && !first.start ? times.opponent_total : times.player_total;
        total = race.movement.countdown != 0 ? restart : quit; // $83:F8DA-F90B
        race.sound_cues = std::move(next.sound_cues);          // the race itself is left as it was
        return times;
    }
    race = next;
    if (race.result_updates != 1) return std::nullopt;
    return race_times(race);
}

} // namespace unirally
