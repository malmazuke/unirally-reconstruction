#pragma once

#include "cartridge_ram.hpp"
#include "front_end.hpp"
#include "input_timer.hpp"
#include "presentation.hpp"
#include "zoom_zoo_movement.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <optional>
#include <span>

namespace unirally::app {

inline constexpr std::uint64_t pal_update_ns = 20'000'000;
inline constexpr std::uint32_t maximum_catch_up_updates = 4;

class PalScheduler {
public:
  explicit PalScheduler(std::uint64_t now_ns);
  std::uint32_t updates_due(std::uint64_t now_ns);
  void pause(std::uint64_t now_ns);
  void resume(std::uint64_t now_ns);
  bool paused() const { return paused_; }
  std::uint64_t next_deadline_ns() const { return next_deadline_ns_; }

private:
  std::uint64_t next_deadline_ns_{};
  bool paused_{};
};

enum class LogicalButton : std::uint8_t {
  B, Y, Select, Start, Up, Down, Left, Right, A, X, LeftShoulder,
  RightShoulder
};

enum class KeyboardKey : std::uint8_t {
  Z, X, Backspace, Return, Up, Down, Left, Right, A, S, Q, W
};

enum class GamepadButton : std::uint8_t {
  South, West, Back, Start, DpadUp, DpadDown, DpadLeft, DpadRight,
  East, North, LeftShoulder, RightShoulder
};

std::uint16_t button_mask(LogicalButton button);
LogicalButton keyboard_mapping(KeyboardKey key);
LogicalButton gamepad_mapping(GamepadButton button);
ControllerButtons controller_buttons(std::uint16_t mask);

class InputState {
public:
  void keyboard(KeyboardKey key, bool pressed);
  void gamepad(std::uint8_t port, GamepadButton button, bool pressed);
  void disconnect(std::uint8_t port);
  void clear();
  std::array<std::uint16_t, 2> snapshot() const;
  std::uint16_t keyboard_mask() const { return keyboard_mask_; }
  std::uint16_t gamepad_mask(std::uint8_t port) const { return gamepad_masks_.at(port); }

private:
  std::uint16_t keyboard_mask_{};
  std::array<std::uint16_t, 2> gamepad_masks_{};
};

struct Viewport { int x{}, y{}, width{}, height{}, scale{}; };
Viewport integer_viewport(int output_width, int output_height);

struct PresentationPosition {
  std::int32_t camera_x{};
  std::int16_t bg1_x{}, bg1_y{}, bg2_x{}, bg2_y{};
};

struct RiderPosePair {
  std::array<std::uint16_t, 2> pose_indices{};
  std::array<bool, 2> reflected{};
};

bool is_recovered_pose_pair(const MovementState &state);

struct LiveFrame {
  RgbFrame frame;
  bool used_pose_fallback{};
};

// Live race pictures for either track.
class LivePresentation {
public:
  // The accepted M3 DRAGSTER v1 renderer, kept for the frozen v1 contracts:
  // only the pose indices/reflection consumed by the bounded M3-02 atlas are
  // held when a pair is unrecovered. The app does not draw through it.
  LiveFrame render(const MovementState &state,
                   const PresentationPosition &position,
                   const PresentationContent &content);
  // Both tracks draw every packed pose (R-0036). Call observe_update once per
  // simulation update so the rider look overlays and the opponent's finish
  // frame (R-0040) follow the race.
  void observe_update(const ZoomZooState& previous,const ZoomZooState& updated,
                      const ClassicContentPack& pack);
  // A rider pose outside the packed tables fails closed in the renderer; the
  // live frame then holds that rider's last drawn pose and reports the frame
  // as a fallback instead of ending the session.
  LiveFrame render_race(const ZoomZooState& state,const ZoomZooState& previous_update,
                        const ClassicRacePresentationContent& content);
  RiderPosePair last_recovered_pose_pair() const { return recovered_pair_; }

private:
  RiderPosePair recovered_pair_{{0x04f9, 0x0263}, {true, true}};
  ClassicRaceHistoryTracker history_{};
  std::array<std::optional<std::uint16_t>, 2> drawn_pose_{};
};

// The `front_end_runner` frame of each update of a race from the menus, its
// loading frames included (R-0106, R-0110): the frame a scripted race
// (`--front-end-inputs`) reads its pads by, and the frame its timeline rows and
// digests are labelled with. The race initializes on its
// `race_initialization_frame` and its n-th update is that frame plus n. The
// loading frames the app waits before the race (with native audio, as the
// original does) are the frames up to and including the initialization frame
// (`start(I, L)` gives I-L+1 through I, the runner's loading frames); without
// the wait the race's first update comes at once. An idle demo's race
// initializes on the frame before the front end's (`start(F - 1, 0)`).
class ScriptedRaceFrames {
public:
  // A race chosen: it initializes on `initialization_frame`, after the app has
  // waited `loading_waited` updates for its loading.
  void start(std::uint32_t initialization_frame, std::uint32_t loading_waited) {
    next_ = initialization_frame + 1U - loading_waited;
  }
  // The frame of the next update (a loading frame or the race's).
  std::uint32_t next() { return next_++; }

private:
  std::uint32_t next_{};
};

// The frame a laboratory input script (`--front-end-inputs`) is read at
// (R-0110): the front end's frame until a notice; a notice's frames count, and
// after it the main menu's frames go on from the notice's end, though the front
// end's own frame goes back to the main menu's first. So a script can drive
// past a notice, and the same script with its rows from the notice's end moved
// back by `offset()` drives `front_end_runner` the way the app went after it.
class ScriptClock {
public:
  // Two seconds of notice at 50 Hz.
  static constexpr std::uint32_t notice_length = 100;
  // The script's frame at the front end's frame, with `notice_left` of a
  // notice's frames still to show (0 when none shows).
  std::uint32_t frame(std::uint32_t front_end_frame,
                      std::uint32_t notice_left) const {
    return front_end_frame + offset_ +
           (notice_left ? notice_length - notice_left : 0U);
  }
  // A notice shown while the front end stood at `frozen_frame` has ended, and
  // the front end went back to the main menu's first frame `main_menu_frame`.
  void notice_ended(std::uint32_t frozen_frame, std::uint32_t main_menu_frame) {
    offset_ += frozen_frame + notice_length - main_menu_frame;
  }
  // How far the script's frames run ahead of the front end's: the frames every
  // notice so far took, and the main-menu frames it went back over.
  std::uint32_t offset() const { return offset_; }

private:
  std::uint32_t offset_{};
};

// What a launch asked for, and what it then gets (APP-PARITY, R-0110). A
// player's launch has native audio and keeps a save file unless told not to; a
// laboratory launch (`--hidden`, `--front-end-inputs` or
// `--fixed-controller-mask`) is silent and keeps no save unless asked, so a
// scripted run never reads or writes the player's own save; a race started by
// `--track` has neither (both need the front end).
struct LaunchRequest {
  bool laboratory{}, track{};
  std::optional<bool>
      audio;              // --audio (or --native-title-menu-audio), --no-audio
  bool save_file_given{}; // --save-file PATH
  bool no_save_file{};    // --no-save-file
};
struct LaunchSettings {
  bool audio{};
  bool audio_asked{};       // explicitly: a failure to start it is an error
  bool default_save_file{}; // keep the save at `default_save_file()`
};
LaunchSettings launch_settings(const LaunchRequest &request);

// The app's front end: power-on, native 1P, 2P and VS menu-race paths, their
// results and continuations (R-0054-R-0058, R-0071), the idle demo (R-0069)
// and the WIPE RAM menu (R-0092). Unavailable scenarios, and the WIPE RAM code
// with a pack older than v36, show a short notice.
class FrontEndSession {
public:
  // `cartridge`: the cartridge RAM power-on finds (a save file), or none.
  explicit FrontEndSession(const ClassicContentPack &pack,
                           const std::optional<CartridgeImage> &cartridge = {});
  // The cartridge RAM now, to save (cartridge_ram.hpp).
  CartridgeImage cartridge() const;
  // One PAL frame from the two ports' masks (`button_mask` bits). True once a
  // race with a native scenario is chosen: `race_scenario()`.
  bool update(const std::array<std::uint16_t, 2> &ports);
  // The same with the pads as the SNES reads them (`$4218`, `$421A`), as the
  // laboratory's input scripts give them.
  bool update(FrontEndPads pads);
  // The front end's own frame since power-on (notices do not count).
  std::uint32_t front_end_frame() const { return state_.frame; }
  // The frame a laboratory input script is read at (`ScriptClock`, R-0110).
  std::uint32_t script_frame() const {
    return script_clock_.frame(state_.frame, notice_frames_);
  }
  // How far the script's frames run ahead of the front end's.
  std::uint32_t script_offset() const { return script_clock_.offset(); }
  // A notice is on the screen: the front end does not run.
  bool notice_showing() const { return notice_frames_ != 0; }
  // This frame's sound queue work (R-0076), empty on a notice's frames.
  const AudioCueList &sound_cues() const { return state_.sound_cues; }
  bool one_player_mode() const { return state_.mode == FrontEndMode::one_player; }
  // The picture shown: the front end's, or a notice.
  RgbFrame frame() const;
  // The front end's own picture, as `front_end_runner` draws it.
  RgbFrame front_end_picture() const { return render_front_end(state_); }
  std::uint32_t frames() const { return frames_; }
  std::uint32_t notices() const { return notices_; }
  std::uint32_t returns_to_menu() const { return returns_; }
  std::uint32_t races() const { return races_; }
  // The front end's screen now, and the rider's medal on the tour chosen last.
  unsigned screen() const { return static_cast<unsigned>(state_.screen); }
  bool demo_race() const { return state_.mode == FrontEndMode::demo; }
  bool league_race() const { return state_.mode == FrontEndMode::league; }
  bool local_race() const {
    return state_.mode == FrontEndMode::two_player || state_.mode == FrontEndMode::versus
           || (state_.mode == FrontEndMode::league && state_.second_rider < 16);
  }
  unsigned tour_medal() const {
    return state_.records.medals[state_.tour_menu.tour * 16U + state_.rider_menu.rider];
  }
  // The idle demo now loading is a split race (`$0DE1`, R-0087).
  bool demo_split_race() const { return state_.demo_split_race; }
  // The name "faedine"'s races are running (`$82:D978`, R-0094).
  bool hunter_races() const { return hunter_races_running(state_); }
  ClassicRaceTrack race_track() const {
    return ClassicRaceTrack{state_.tour_menu.track};
  }
  std::uint32_t race_loading_frames() const {
    return unirally::race_loading_frames(state_);
  }
  // The frame the race now loading initializes on (`race_initialization_frame`,
  // R-0106).
  std::uint32_t race_initialization_frame() const {
    return unirally::race_initialization_frame(state_);
  }
  // The sound load cues' timing of the race now loading.
  RaceSoundLoadTiming race_sound_load_timing() const {
    return unirally::race_sound_load_timing(state_);
  }
  // The race now loading starts `frames` later than the measured table's
  // (R-0120).
  void shift_race_start(std::int32_t frames) {
    state_.race_start_shift = frames;
  }
  // The song counter value the race now loading plays (R-0077).
  std::uint8_t race_song() const { return state_.race_song; }
  std::span<const std::uint8_t> rider_names() const { return state_.records.rider_names; }
  // The race NOW PLAYING chose, with its rider, opponent and tutorial hints.
  ClassicRaceScenario race_scenario() const {
    if (demo_race()) {
      auto scenario = classic_race_scenario(ClassicRaceTrack{state_.tour_menu.track});
      scenario.pairing = {state_.rider_menu.rider, state_.now_playing.opponent};
      // The demo's setup skips the race count (`$83:C9F6-CA05`): `$77:10B1`
      // as it stands.
      scenario.race_counter = state_.records.race_song_counter;
      // Labelled by its absolute frame: a demo state's clock gives its start
      // (R-0087).
      scenario.initialization_frame = state_.frame - 1U;
      // `$82:D978` (R-0094): the name "faedine" gives the demo HUNTER's
      // effects; its tier only in a one-view race (`$0C6D`).
      scenario.hunter_tour = scenario.hunter_tour ||
                             (hunter_races_running(state_) && !demo_split_race());
      return scenario;
    }
    auto scenario = local_race() ? local_race_scenario(state_)
                                 : one_player_race_scenario(state_);
    scenario.race_counter =
        state_.race_song; // `$77:10B1` after this race's count (R-0084)
    // `$82:D978`: the name "faedine" gives any track HUNTER's effects (R-0094).
    scenario.hunter_tour = scenario.hunter_tour || hunter_races_running(state_);
    return scenario;
  }
  // Colours 96-111 as the menus leave them to the race: NEON (track 42) never reloads or cycles
  // them (R-0068).
  std::array<std::uint8_t, 32> race_leftover_colours() const {
    std::array<std::uint8_t, 32> colours{};
    std::copy_n(state_.video.cgram.begin() + 96 * 2, colours.size(), colours.begin());
    return colours;
  }
  // The race is over for the menus (`update_race_for_menus`): its result load
  // has begun, or its pause menu quit or restarted it. The front end takes over
  // with its times.
  void return_from_race(const ZoomZooState &race, const RaceTimes &times);
  // The cartridge RAM a race writes (R-0111): on each of its loading frames
  // (the front end's frame), and after each race update (its increments past
  // rider 1's tallies, R-0098, and the tutorial bits).
  void race_loading_frame(std::uint32_t frame) {
    update_race_loading(state_, frame);
  }
  void update_race_cartridge(const ZoomZooState &race) {
    unirally::update_race_cartridge(state_, race);
  }
  void return_from_demo(std::uint32_t exit_frame, std::uint16_t demo_elapsed);

private:
  FrontEndContent content_;
  FrontEndState state_ = start_front_end();
  std::optional<FrontEndState> main_menu_;
  static constexpr std::uint32_t notice_length = ScriptClock::notice_length;
  std::uint32_t notice_frames_{}, frames_{}, notices_{}, returns_{}, races_{};
  ScriptClock script_clock_;
  FrontEndMode notice_mode_{};
};

// A track --track starts: one with a race scenario (R-0046, R-0050), not a stunt event. A race
// started by --track ends on the race's own Classic result screen; a stunt event's result is the
// menus' (R-0067), so a stunt event is started from the menus only.
bool native_race_track(ClassicRaceTrack track);
// A menu-selected 1P, 2P or VS race is native when its track has a scenario.
bool native_menu_race(const FrontEndState &state);

// A port's mask as the SNES reads the pad (`$4218`: B in bit 15 ... R in bit
// 4).
std::uint16_t snes_pad_word(std::uint16_t mask);

} // namespace unirally::app
