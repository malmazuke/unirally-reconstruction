#include "content_pack.hpp"
#include "first_race_start.hpp"
#include "frontend.hpp"
#include "lab_outputs.hpp"
#include "movement.hpp"
#include "presentation.hpp"
#include "race_camera.hpp"
#include "race_sound.hpp"
#include "save_file.hpp"
#include "sdl_audio.hpp"
#include "zoom_zoo_pack.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <array>
#include <charconv>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace {
using unirally::app::GamepadButton;
using unirally::app::KeyboardKey;

template <typename T, void (*Destroy)(T *)> struct SdlDeleter {
  void operator()(T *value) const { Destroy(value); }
};
using Window =
    std::unique_ptr<SDL_Window, SdlDeleter<SDL_Window, SDL_DestroyWindow>>;
using Renderer = std::unique_ptr<SDL_Renderer,
                                 SdlDeleter<SDL_Renderer, SDL_DestroyRenderer>>;
using Texture =
    std::unique_ptr<SDL_Texture, SdlDeleter<SDL_Texture, SDL_DestroyTexture>>;
using Gamepad =
    std::unique_ptr<SDL_Gamepad, SdlDeleter<SDL_Gamepad, SDL_CloseGamepad>>;

struct SdlQuitter {
  ~SdlQuitter() { SDL_Quit(); }
};

std::runtime_error sdl_error(std::string_view operation) {
  return std::runtime_error(std::string(operation) + ": " + SDL_GetError());
}

std::optional<KeyboardKey> keyboard_key(SDL_Scancode key) {
  switch (key) {
  case SDL_SCANCODE_Z:
    return KeyboardKey::Z;
  case SDL_SCANCODE_X:
    return KeyboardKey::X;
  case SDL_SCANCODE_BACKSPACE:
    return KeyboardKey::Backspace;
  case SDL_SCANCODE_RETURN:
    return KeyboardKey::Return;
  case SDL_SCANCODE_UP:
    return KeyboardKey::Up;
  case SDL_SCANCODE_DOWN:
    return KeyboardKey::Down;
  case SDL_SCANCODE_LEFT:
    return KeyboardKey::Left;
  case SDL_SCANCODE_RIGHT:
    return KeyboardKey::Right;
  case SDL_SCANCODE_A:
    return KeyboardKey::A;
  case SDL_SCANCODE_S:
    return KeyboardKey::S;
  case SDL_SCANCODE_Q:
    return KeyboardKey::Q;
  case SDL_SCANCODE_W:
    return KeyboardKey::W;
  default:
    return std::nullopt;
  }
}

std::optional<GamepadButton> gamepad_button(Uint8 button) {
  switch (button) {
  case SDL_GAMEPAD_BUTTON_SOUTH:
    return GamepadButton::South;
  case SDL_GAMEPAD_BUTTON_WEST:
    return GamepadButton::West;
  case SDL_GAMEPAD_BUTTON_BACK:
    return GamepadButton::Back;
  case SDL_GAMEPAD_BUTTON_START:
    return GamepadButton::Start;
  case SDL_GAMEPAD_BUTTON_DPAD_UP:
    return GamepadButton::DpadUp;
  case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
    return GamepadButton::DpadDown;
  case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
    return GamepadButton::DpadLeft;
  case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
    return GamepadButton::DpadRight;
  case SDL_GAMEPAD_BUTTON_EAST:
    return GamepadButton::East;
  case SDL_GAMEPAD_BUTTON_NORTH:
    return GamepadButton::North;
  case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:
    return GamepadButton::LeftShoulder;
  case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:
    return GamepadButton::RightShoulder;
  default:
    return std::nullopt;
  }
}

struct OpenGamepad {
  SDL_JoystickID id{};
  Gamepad handle;
};

class Gamepads {
public:
  explicit Gamepads(unirally::app::InputState &input) : input_(input) {}

  bool added(SDL_JoystickID id) {
    if (port_for(id))
      return false;
    const auto empty = std::find_if(slots_.begin(), slots_.end(),
                                    [](const auto &slot) { return !slot; });
    if (empty == slots_.end())
      return false;
    Gamepad opened(SDL_OpenGamepad(id));
    if (!opened)
      throw sdl_error("cannot open gamepad");
    const auto port = static_cast<std::size_t>(empty - slots_.begin());
    *empty = OpenGamepad{id, std::move(opened)};
    std::cout << "Gamepad connected to controller port " << port << ": "
              << SDL_GetGamepadName(empty->value().handle.get()) << '\n';
    return true;
  }

  // Returns whether the removal cleared a held button.
  bool removed(SDL_JoystickID id) {
    const auto port = port_for(id);
    if (!port)
      return false;
    const bool held = input_.gamepad_mask(*port) != 0;
    input_.disconnect(*port);
    slots_[*port].reset();
    std::cout << "Gamepad removed from controller port " << unsigned(*port)
              << '\n';
    return held;
  }

  // The port a mapped button reached, if any.
  std::optional<std::uint8_t> button(SDL_JoystickID id, Uint8 button,
                                     bool pressed) {
    const auto port = port_for(id);
    const auto mapped = gamepad_button(button);
    if (!port || !mapped)
      return std::nullopt;
    input_.gamepad(*port, *mapped, pressed);
    return port;
  }

private:
  std::optional<std::uint8_t> port_for(SDL_JoystickID id) const {
    for (std::uint8_t port = 0; port < slots_.size(); ++port)
      if (slots_[port] && slots_[port]->id == id)
        return port;
    return std::nullopt;
  }
  unirally::app::InputState &input_;
  std::array<std::optional<OpenGamepad>, 2> slots_{};
};

struct Options {
  std::filesystem::path pack;
  std::uint32_t maximum_updates{};
  std::optional<std::uint16_t> fixed_controller_mask;
  bool hidden{};
  // --audio (its old name --native-title-menu-audio) or --no-audio; unset, a
  // player's launch has audio and a laboratory launch none (launch_settings).
  std::optional<bool> audio;
  unirally::ClassicRaceTrack track{unirally::ClassicRaceTrack::Dragster};
  bool track_given{}; // without --track the app starts at power-on (the front
                      // end)
  // The front end's pads by its frame, from a laboratory input script
  // (smoke-test aid).
  std::map<std::uint32_t, unirally::FrontEndPads> front_end_inputs;
  // Each frame's submitted sound queue work, as `front_end_runner --sound-cues`
  // writes it.
  std::filesystem::path audio_cue_log;
  // The cartridge RAM kept between runs (SAVE-FILES): loaded at power-on,
  // written whenever it changes. Without it a player's launch keeps the
  // default save file (`default_save_file`) unless --no-save-file.
  std::filesystem::path save_file;
  bool no_save_file{};
  // front_end_runner's per-frame outputs (R-0110): `--race-timeline` (two-pad
  // races and idle demos), `--one-player-timeline` and `--frame-digests`
  // (each frame's picture).
  std::filesystem::path race_timeline, one_player_timeline, frame_digests;
};

// "frame pad1 pad2" rows, the pads as hex SNES words, as `front_end_runner`
// reads them.
std::map<std::uint32_t, unirally::FrontEndPads>
read_front_end_inputs(const std::filesystem::path &path) {
  std::ifstream in(path);
  if (!in)
    throw std::invalid_argument("cannot open --front-end-inputs");
  std::map<std::uint32_t, unirally::FrontEndPads> rows;
  std::uint32_t frame{};
  std::string one, two;
  while (in >> frame >> one >> two)
    rows[frame] = {static_cast<std::uint16_t>(std::stoul(one, nullptr, 16)),
                   static_cast<std::uint16_t>(std::stoul(two, nullptr, 16))};
  return rows;
}

// The laboratory script carries SNES pad words, while the live bridge takes
// logical button masks. A scripted race uses the same two ports as a gamepad.
std::array<std::uint16_t, 2> logical_masks(unirally::FrontEndPads pads) {
  std::array<std::uint16_t, 2> masks{};
  for (unsigned bit = 0; bit < 12; ++bit) {
    const auto snes_bit = static_cast<std::uint16_t>(0x8000U >> bit);
    if (pads.one & snes_bit)
      masks[0] = static_cast<std::uint16_t>(masks[0] | (1U << bit));
    if (pads.two & snes_bit)
      masks[1] = static_cast<std::uint16_t>(masks[1] | (1U << bit));
  }
  return masks;
}

std::uint32_t parse_updates(std::string_view value) {
  std::uint32_t parsed{};
  const auto result =
      std::from_chars(value.data(), value.data() + value.size(), parsed);
  if (result.ec != std::errc{} || result.ptr != value.data() + value.size() ||
      parsed == 0)
    throw std::invalid_argument("--updates requires a positive integer");
  return parsed;
}

std::uint16_t parse_controller_mask(std::string_view value) {
  unsigned parsed{};
  const auto result =
      std::from_chars(value.data(), value.data() + value.size(), parsed);
  if (result.ec != std::errc{} || result.ptr != value.data() + value.size() ||
      parsed > 0xffffU)
    throw std::invalid_argument(
        "--fixed-controller-mask requires an integer from 0 through 65535");
  return static_cast<std::uint16_t>(parsed);
}

void print_help() {
  std::cout
      << "Usage: unirally --content-pack PATH [--track dragster|zoom-zoo|NN] "
         "[--updates N] [--hidden]\n"
      << "       NN: a race track's number (its index in the ROM) with a "
         "recovered scenario;\n"
      << "       not a stunt event (2, 7, 12, 17, 22, 27, 32, 37, 42), which "
         "the menus start\n"
      << "       unirally --supported-profiles   (print the pack profiles this "
         "build reads)\n"
      << "Without --track it starts at power-on: the Nintendo screen, the "
         "title and the main menu;\n"
      << "1P leads to the one-player screens and the race chosen there. With "
         "--track it starts in\n"
      << "that race. PAL 50 Hz.\n"
      << "Keyboard: arrows, Z=B, X=Y, A=A, S=X, Q=L, W=R, Enter=Start.\n"
      << "Gamepad: D-pad, South=B, West=Y, East=A, North=X, shoulders=L/R, "
         "Start, Back=Select;\n"
      << "the analog stick is not mapped. Either gamepad exits the idle demo.\n"
      << "Native audio plays from power-on (v31 pack: title and menus; v32 and "
         "later: also the\n"
      << "one-player game, 2P, VS, LEAGUE, OPTIONS and the idle demos); "
         "--no-audio turns it off.\n"
      << "A pack without native audio, or no audio device, runs silent. "
         "--audio (formerly\n"
      << "--native-title-menu-audio) asks for it: then either is an error.\n"
      << "Saves: the cartridge RAM (records, players, leagues, open tours) is "
         "kept between runs,\n"
      << "loaded at power-on and written when it changes, in "
#if defined(__APPLE__)
         "~/Library/Application Support/Unirally/unirally.sav"
#elif defined(_WIN32)
         "%APPDATA%\\Unirally\\unirally.sav"
#else
         "$XDG_DATA_HOME/unirally/unirally.sav (~/.local/share/unirally)"
#endif
         ";\n"
      << "--save-file PATH keeps it there instead, --no-save-file keeps none. "
         "An emulator's 8 KiB\n"
      << "save of this ROM loads too.\n"
      << "Laboratory runs (--hidden, --front-end-inputs, "
         "--fixed-controller-mask) are silent and\n"
      << "keep no save unless given --audio or --save-file; --track races have "
         "neither.\n"
      << "Laboratory outputs, in front_end_runner's form: --race-timeline "
         "FILE, "
         "--one-player-timeline\n"
      << "FILE, --frame-digests FILE (every frame's picture), --audio-cue-log "
         "FILE (with audio).\n";
}

std::optional<Options> options(int argc, char **argv) {
  Options result;
  for (int index = 1; index < argc; ++index) {
    const std::string_view option(argv[index]);
    if (option == "--help" || option == "-h") {
      print_help();
      return std::nullopt;
    }
    if (option == "--hidden") {
      result.hidden = true;
      continue;
    }
    if (option == "--audio" || option == "--native-title-menu-audio") {
      result.audio = true;
      continue;
    }
    if (option == "--no-audio") {
      result.audio = false;
      continue;
    }
    if (option == "--no-save-file") {
      result.no_save_file = true;
      continue;
    }
    if (option == "--supported-profiles") {
      for (const auto profile : unirally::supported_pack_profiles())
        std::cout << profile << '\n';
      return std::nullopt;
    }
    if (index + 1 >= argc)
      throw std::invalid_argument(std::string(option) + " requires a value");
    const std::string_view value(argv[++index]);
    if (option == "--track") {
      result.track_given = true;
      if (value == "dragster")
        result.track = unirally::ClassicRaceTrack::Dragster;
      else if (value == "zoom-zoo")
        result.track = unirally::ClassicRaceTrack::ZoomZoo;
      else {
        unsigned track_index{};
        const auto parsed_index = std::from_chars(
            value.data(), value.data() + value.size(), track_index);
        if (parsed_index.ec != std::errc{} ||
            parsed_index.ptr != value.data() + value.size() ||
            track_index > 44U ||
            !unirally::app::native_race_track(unirally::ClassicRaceTrack{
                static_cast<std::uint8_t>(track_index)}))
          throw std::invalid_argument(
              "unknown track: use dragster, zoom-zoo or the number of a race "
              "track with a recovered scenario (not a stunt event)");
        result.track =
            unirally::ClassicRaceTrack{static_cast<std::uint8_t>(track_index)};
      }
    } else if (option == "--content-pack")
      result.pack = value;
    else if (option == "--updates")
      result.maximum_updates = parse_updates(value);
    else if (option == "--fixed-controller-mask")
      result.fixed_controller_mask = parse_controller_mask(value);
    else if (option == "--front-end-inputs")
      result.front_end_inputs = read_front_end_inputs(value);
    else if (option == "--audio-cue-log")
      result.audio_cue_log = value;
    else if (option == "--save-file")
      result.save_file = value;
    else if (option == "--race-timeline")
      result.race_timeline = value;
    else if (option == "--one-player-timeline")
      result.one_player_timeline = value;
    else if (option == "--frame-digests")
      result.frame_digests = value;
    else
      throw std::invalid_argument("unknown option: " + std::string(option));
  }
  if (result.pack.empty())
    throw std::invalid_argument("--content-pack is required; use `project.py "
                                "frontend run` for first-launch extraction");
  return result;
}

// The laboratory's cue lines: enqueues, dispatch sites, loads and unresolved
// rotation cues.
void write_audio_cues(std::ofstream &out, std::uint32_t frame,
                      const unirally::AudioCueList &cues) {
  for (const auto &cue : cues)
    switch (cue.kind) {
    case unirally::AudioCueKind::enqueue:
      out << frame << " E " << unsigned(cue.command) << ' '
          << unsigned(cue.parameter) << '\n';
      break;
    case unirally::AudioCueKind::dispatch:
      out << frame << " D " << unirally::audio_dispatch_site_name(cue.site)
          << '\n';
      break;
    case unirally::AudioCueKind::load:
      out << frame << " L ";
      if (cue.load == unirally::AudioSessionLoad::race)
        out << "race-" << unsigned(unirally::race_song_resource(cue.parameter))
            << " t" << unsigned(cue.command);
      else
        out << unirally::audio_session_name(cue.load);
      out << '\n';
      break;
    case unirally::AudioCueKind::rotation:
      out << frame << " R " << unsigned(cue.command) << ' '
          << unsigned(cue.parameter) << '\n';
      break;
    }
}

// A laboratory script's pads for a frame: both released when it has no row.
unirally::FrontEndPads
script_pads(const std::map<std::uint32_t, unirally::FrontEndPads> &rows,
            std::uint32_t frame) {
  const auto row = rows.find(frame);
  return row == rows.end() ? unirally::FrontEndPads{} : row->second;
}

// A laboratory output file, or none when its option is not given.
std::ofstream open_output(const std::filesystem::path &path,
                          std::string_view option) {
  std::ofstream out;
  if (path.empty())
    return out;
  out.open(path);
  if (!out)
    throw std::runtime_error("cannot create " + std::string(option));
  return out;
}

// The launch's settings for these options (launch_settings, R-0110).
unirally::app::LaunchSettings settings_for(const Options &options) {
  unirally::app::LaunchRequest request;
  request.laboratory = options.hidden || !options.front_end_inputs.empty() ||
                       options.fixed_controller_mask.has_value();
  request.track = options.track_given;
  request.audio = options.audio;
  request.save_file_given = !options.save_file.empty();
  request.no_save_file = options.no_save_file;
  return unirally::app::launch_settings(request);
}

// Native audio, if the launch has it. A launch that did not ask for it runs
// silent, as the app did before audio was the default, when the pack has no
// native audio (before v31) or no audio device starts; one that asked fails.
std::unique_ptr<unirally::app::SdlTitleMenuAudio>
start_audio(const unirally::app::LaunchSettings &settings,
            const unirally::ClassicContentPack &pack,
            const std::optional<unirally::CartridgeImage> &saved) {
  if (!settings.audio) {
    std::cout << "Audio playback disabled.\n";
    return {};
  }
  const auto silent = [&](const std::string &why) {
    std::cout << "Audio playback disabled: " << why << ".\n";
    return std::unique_ptr<unirally::app::SdlTitleMenuAudio>{};
  };
  if (pack.optional_entry("audio.hunter-graphics-work-directory").empty()) {
    if (settings.audio_asked)
      throw std::invalid_argument(
          "--audio requires a v31 or later content pack");
    return silent(
        "this content pack has no native audio (v31 and later have it)");
  }
  if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
    if (settings.audio_asked)
      throw sdl_error("SDL audio initialization failed");
    return silent(std::string("no audio: ") + SDL_GetError());
  }
  try {
    auto audio =
        std::make_unique<unirally::app::SdlTitleMenuAudio>(pack, saved);
    std::cout << "Native audio enabled.\n";
    return audio;
  } catch (const std::exception &error) {
    if (settings.audio_asked)
      throw;
    return silent(std::string("native audio did not start: ") + error.what());
  }
}

// The save file the launch keeps, if any (R-0110). The default save, which the
// player did not ask for, degrades as audio does: one that cannot be read
// leaves the launch without a save, with a note. A damaged one (not 8 KiB) is
// refused and kept as it is, its message naming --no-save-file. A save the
// player named with --save-file that cannot be used is an error.
std::optional<unirally::app::SaveFile>
open_save_file(const unirally::app::LaunchSettings &settings,
               const std::filesystem::path &given) {
  const auto path =
      settings.default_save_file ? unirally::app::default_save_file() : given;
  if (path.empty()) {
    std::cout << "Save file: none"
              << (settings.default_save_file ? " (no home folder)" : "")
              << '\n';
    return std::nullopt;
  }
  try {
    std::optional<unirally::app::SaveFile> save(std::in_place, path);
    std::cout << "Save file: " << path.string()
              << (save->loaded() ? " (loaded)" : " (new)") << '\n';
    return save;
  } catch (const unirally::app::DamagedSaveFile &) {
    throw;
  } catch (const std::exception &error) {
    if (!settings.default_save_file)
      throw;
    std::cout << "Save file: none (cannot use " << path.string() << ": "
              << error.what() << ")\n";
    return std::nullopt;
  }
}

std::string window_title(const std::string &track_name) {
  return "Unirally \u2014 Classic / " + track_name;
}

struct RuntimeContent {
  explicit RuntimeContent(const std::filesystem::path &path) : pack(path) {}
  unirally::ClassicContentPack pack;
};

void draw(SDL_Renderer *renderer, SDL_Texture *texture,
          const unirally::RgbFrame &frame) {
  if (!SDL_UpdateTexture(texture, nullptr, frame.pixels.data(),
                         static_cast<int>(unirally::RgbFrame::width * 3)))
    throw sdl_error("cannot update presentation texture");
  int width{}, height{};
  if (!SDL_GetCurrentRenderOutputSize(renderer, &width, &height))
    throw sdl_error("cannot query renderer output size");
  const auto view = unirally::app::integer_viewport(width, height);
  if (!SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255) ||
      !SDL_RenderClear(renderer))
    throw sdl_error("cannot clear renderer");
  const SDL_FRect destination{
      static_cast<float>(view.x), static_cast<float>(view.y),
      static_cast<float>(view.width), static_cast<float>(view.height)};
  if (!SDL_RenderTexture(renderer, texture, nullptr, &destination))
    throw sdl_error("cannot draw presentation texture");
  if (!SDL_RenderPresent(renderer))
    throw sdl_error("cannot present rendered frame");
}
} // namespace

int main(int argc, char **argv) try {
  const auto parsed = options(argc, argv);
  if (!parsed)
    return 0;
  const auto settings = settings_for(*parsed);
  RuntimeContent content(parsed->pack); // validate before SDL or gameplay
  auto track = parsed->track;           // NOW PLAYING can choose another race
  const bool zoom_zoo = track == unirally::ClassicRaceTrack::ZoomZoo;
  // Both tracks run the shared race engine (R-0038) and are drawn by the shared
  // renderer from their own track content. DRAGSTER's trick, landing, reversal
  // and finish tables are track-independent ROM tables that only the two-track
  // pack carries; the 25-entry DRAGSTER pack cannot play them.
  if (!zoom_zoo &&
      content.pack.optional_entry("zoom.landing-response-matrices").empty())
    throw std::invalid_argument(
        "DRAGSTER and the other tracks need the full content pack for jumps, "
        "brakes, reversal and tricks; "
        "create it from your ROM with: python3 tools/project.py frontend run "
        "--track dragster "
        "--pack local/classic-pal-crawler-tracks-v28.pack --rom PATH");
  auto zoom_content = unirally::classic_race_content(content.pack, track);
  auto race_presentation =
      unirally::classic_race_presentation_content(content.pack, track);
  // The race on its own restarts from the pause menu; a race from the menus
  // takes fresh content, which quits.
  race_presentation.pause_second_choice =
      unirally::ClassicRacePresentationContent::PauseSecondChoice::restart;
  auto zoom_state = unirally::classic_race_start(
      zoom_content, unirally::classic_race_scenario(track));
  auto &state = zoom_state.movement;
  auto zoom_hud_state =
      zoom_state; // State before the latest update, for the HUD.
  unsigned restarts = 0;
  // A restart from the stable result proves a completed race; one from the
  // pause menu does not.
  unsigned results_reached = 0, result_restarts = 0, pause_restarts = 0;

  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
    throw sdl_error("SDL initialization failed");
  SdlQuitter quit;
  const auto flags =
      SDL_WINDOW_RESIZABLE | (parsed->hidden ? SDL_WINDOW_HIDDEN : 0U);
  Window window(SDL_CreateWindow(
      window_title(race_presentation.track_name).c_str(), 768, 672, flags));
  if (!window)
    throw sdl_error("window creation failed");
  if (!SDL_SetWindowMinimumSize(window.get(), 256, 224))
    throw sdl_error("cannot set minimum window size");
  Renderer renderer(SDL_CreateRenderer(window.get(), nullptr));
  if (!renderer)
    throw sdl_error("renderer creation failed");
  Texture texture(SDL_CreateTexture(renderer.get(), SDL_PIXELFORMAT_RGB24,
                                    SDL_TEXTUREACCESS_STREAMING, 256, 224));
  if (!texture)
    throw sdl_error("texture creation failed");
  if (!SDL_SetTextureScaleMode(texture.get(), SDL_SCALEMODE_NEAREST))
    throw sdl_error("cannot select nearest-neighbor scaling");

  std::cout << "Classic pack validated: " << parsed->pack << '\n'
            << "PAL scheduler: 50 Hz, maximum catch-up 4 updates\n";

  unirally::app::InputState input;
  Gamepads gamepads(input);
  unirally::app::PalScheduler scheduler(SDL_GetTicksNS());
  bool running = true, redraw = true;
  std::uint32_t updates{};
  std::uint32_t rendered_frames{}, pose_fallback_frames{};
  std::uint32_t identical_redraws{}, current_identical_run{},
      longest_identical_run{};
  std::uint32_t identical_fallback_race_redraws{},
      current_identical_fallback_race_run{},
      longest_identical_fallback_race_run{};
  std::optional<unirally::RgbFrame> previous_frame;
  std::uint32_t mapped_key_down_events{}, mapped_key_up_events{};
  // Opponent trick telemetry. The multi-axis branch is what aborted before it
  // was recovered, and it is invisible in the other counters, so a live run
  // can otherwise only show the absence of a crash rather than the presence of
  // the repaired path. seen_selectors is a bitmask over selector values 0-7.
  std::uint32_t opponent_trick_updates{}, opponent_multi_axis_updates{},
      seen_selectors{};
  // Gamepad witnesses, separate from the keyboard so a live run can show which
  // drove it.
  std::uint32_t gamepad_connections{}, gamepad_button_down_events{},
      gamepad_button_up_events{}, gamepad_buttons_pressed{},
      gamepad_nonzero_updates{}, gamepad_only_updates{},
      gamepad_pause_openings{}, gamepad_only_restarts{}, gamepad_removals{},
      gamepad_removal_active_clears{};
  std::uint32_t nonzero_input_updates{}, simultaneous_input_updates{};
  std::uint32_t neutral_updates_after_input{}, focus_loss_events{};
  std::uint32_t focus_loss_nonzero_clears{};
  bool observed_nonzero_input{};
  std::array<std::uint16_t, 2> last_ports{};
  unirally::app::LivePresentation live_presentation;
  bool reported_held_frame{};
  // Without --track the session starts at power-on; NOW PLAYING's Race starts
  // the race.
  auto save_file = open_save_file(settings, parsed->save_file);
  std::optional<unirally::CartridgeImage> saved;
  if (save_file)
    saved = save_file->loaded();
  std::optional<unirally::app::FrontEndSession> front_end;
  if (!parsed->track_given)
    front_end.emplace(content.pack, saved);
  const auto native_audio = start_audio(settings, content.pack, saved);
  // During a race the front end waits here for the race's result load.
  std::optional<unirally::app::FrontEndSession> waiting_front_end;
  std::uint32_t demo_race_updates = 0;
  unirally::app::ScriptedRaceFrames scripted_race;
  bool notice_was_showing = false;
  // The last update was one of a race's loading frames: the screen is blank.
  bool race_loading_shown = false;
  // Native audio past the main menu's exit (D-0010): with it, a race waits its
  // track's measured loading frames, as the original does, while the race's
  // sound program loads (R-0077: every track and song); production stops
  // where the sound domain is not recovered (a race with no measured loading).
  // The idle demo's race has no sound session and starts at once (R-0096).
  // `race_start_update` is the app update the waiting race initializes on (0
  // when no race waits its loading), counted in app updates, not front-end
  // frames.
  std::uint32_t race_loading_remaining = 0, race_start_update = 0;
  // The first race after power-on starts when the sound model says its session
  // ends (R-0120), which the producer knows long before the measured table's
  // last loading frames, where the app asks.
  constexpr std::uint32_t race_start_decision = 5; // loading frames left
  bool sound_session_loaded = false, first_race_loading = false;
  bool audio_stopped = false;
  auto audio_cue_log = open_output(parsed->audio_cue_log, "--audio-cue-log");
  auto race_timeline = open_output(parsed->race_timeline, "--race-timeline");
  auto one_player_timeline =
      open_output(parsed->one_player_timeline, "--one-player-timeline");
  auto frame_digests = open_output(parsed->frame_digests, "--frame-digests");
  // A picture's digest line, labelled with front_end_runner's frame (R-0110).
  const auto write_picture_digest = [&](std::uint32_t frame,
                                        const unirally::RgbFrame &picture) {
    frame_digests << unirally::digest_line(frame, 'P',
                                           unirally::ppm_picture(picture));
  };
  while (running) {
    SDL_Event event{};
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_EVENT_QUIT:
        running = false;
        break;
      case SDL_EVENT_WINDOW_FOCUS_LOST:
        ++focus_loss_events;
        if (input.snapshot() != std::array<std::uint16_t, 2>{})
          ++focus_loss_nonzero_clears;
        input.clear();
        scheduler.pause(SDL_GetTicksNS());
        if (native_audio)
          native_audio->set_paused(true);
        break;
      case SDL_EVENT_WINDOW_FOCUS_GAINED:
        scheduler.resume(SDL_GetTicksNS());
        if (native_audio)
          native_audio->set_paused(false);
        break;
      case SDL_EVENT_WINDOW_EXPOSED:
      case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        redraw = true;
        break;
      case SDL_EVENT_KEY_DOWN:
      case SDL_EVENT_KEY_UP:
        if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat &&
            event.key.scancode == SDL_SCANCODE_RETURN &&
            zoom_state.result_updates &&
            zoom_state.result_updates ==
                unirally::stable_result_updates(zoom_state)) {
          unirally::restart_zoom_zoo(zoom_state, zoom_content);
          zoom_hud_state = zoom_state;
          input.clear();
          live_presentation = unirally::app::LivePresentation{};
          ++restarts;
          ++result_restarts;
          redraw = true;
          break;
        }
        if (const auto key = keyboard_key(event.key.scancode)) {
          input.keyboard(*key, event.type == SDL_EVENT_KEY_DOWN);
          if (event.type == SDL_EVENT_KEY_DOWN)
            ++mapped_key_down_events;
          else
            ++mapped_key_up_events;
        }
        break;
      case SDL_EVENT_GAMEPAD_ADDED:
        if (gamepads.added(event.gdevice.which))
          ++gamepad_connections;
        break;
      case SDL_EVENT_GAMEPAD_REMOVED:
        ++gamepad_removals;
        if (gamepads.removed(event.gdevice.which))
          ++gamepad_removal_active_clears;
        break;
      case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
      case SDL_EVENT_GAMEPAD_BUTTON_UP: {
        const bool down = event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN;
        if (gamepads.button(event.gbutton.which, event.gbutton.button, down) ==
            std::uint8_t{0}) {
          if (down) {
            ++gamepad_button_down_events;
            if (event.gbutton.button < 32)
              gamepad_buttons_pressed |= 1U << event.gbutton.button;
          } else {
            ++gamepad_button_up_events;
          }
        }
        break;
      }
      default:
        break;
      }
    }

    const auto now = SDL_GetTicksNS();
    const auto due = scheduler.updates_due(now);
    for (std::uint32_t index = 0; index < due; ++index) {
      auto ports = input.snapshot();
      const auto gamepad_mask = input.gamepad_mask(0);
      const bool gamepad_only = gamepad_mask != 0 && input.keyboard_mask() == 0;
      if (gamepad_mask != 0)
        ++gamepad_nonzero_updates;
      if (gamepad_only)
        ++gamepad_only_updates;
      if (parsed->fixed_controller_mask.has_value())
        ports[0] = *parsed->fixed_controller_mask;
      // Every update of a race from the menus, its loading frames and an idle
      // demo's race included, is a front_end_runner frame (R-0106, R-0110). A
      // scripted race reads the script there, as the runner does: one-player
      // and two-human races, and the idle demo's race, where a pad only ends
      // the demo (`update_demo_controllers`, R-0096). After a notice the
      // script runs ahead of the front end's frames (`script_offset`).
      std::optional<std::uint32_t> race_frame;
      if (waiting_front_end) {
        race_frame = scripted_race.next();
        if (!parsed->front_end_inputs.empty())
          ports = logical_masks(
              script_pads(parsed->front_end_inputs,
                          *race_frame + waiting_front_end->script_offset()));
      }
      last_ports = ports;
      if (ports[0] != 0) {
        ++nonzero_input_updates;
        observed_nonzero_input = true;
        if ((ports[0] & static_cast<std::uint16_t>(ports[0] - 1U)) != 0)
          ++simultaneous_input_updates;
      } else if (observed_nonzero_input) {
        ++neutral_updates_after_input;
      }
      std::array<std::uint16_t, 2> audio_words{};
      unirally::AudioCueList audio_cues;
      if (native_audio) {
        audio_words = {unirally::app::snes_pad_word(ports[0]),
                       unirally::app::snes_pad_word(ports[1])};
        if (front_end && !parsed->front_end_inputs.empty()) {
          const auto pads =
              script_pads(parsed->front_end_inputs, front_end->script_frame());
          audio_words = {pads.one, pads.two};
        }
      }
      bool race_chosen = false;
      // The front end's frame this update is, for its picture's digest; none
      // on a notice's frames, which front_end_runner does not have.
      std::optional<std::uint32_t> front_end_digest_frame;
      if (front_end && !front_end->notice_showing())
        front_end_digest_frame = front_end->front_end_frame();
      if (front_end && !parsed->front_end_inputs.empty()) {
        race_chosen = front_end->update(
            script_pads(parsed->front_end_inputs, front_end->script_frame()));
      } else if (front_end) {
        race_chosen = front_end->update(ports);
      }
      if (front_end && notice_was_showing && !front_end->notice_showing())
        std::cout << "Front end: notice ended; the main menu resumes at "
                     "front-end frame "
                  << front_end->front_end_frame() << ", script frame "
                  << front_end->script_frame() << '\n';
      if (front_end)
        notice_was_showing = front_end->notice_showing();
      // The race's choice is no picture of the runner's (it draws none on the
      // frame NOW PLAYING or the demo's title ends).
      if (frame_digests && front_end_digest_frame && !race_chosen)
        write_picture_digest(*front_end_digest_frame,
                             front_end->front_end_picture());
      if (front_end) {
        audio_cues = front_end->sound_cues();
        if (race_chosen && native_audio && !audio_stopped &&
            !front_end->demo_race()) {
          // The cued producer covers the races the menus reach with a measured
          // loading (R-0076, R-0077: every one-player race, local and league
          // races on tracks 0-4) and the idle demos; any other stops the audio.
          const auto loading = front_end->race_loading_frames();
          if (loading == 0)
            audio_stopped = true;
          else {
            race_loading_remaining = loading;
            race_start_update = updates + loading;
            first_race_loading = !sound_session_loaded;
          }
        }
        if (race_chosen) {
          // The race NOW PLAYING chose, if it is not the one the app started
          // with.
          const auto scenario = front_end->race_scenario();
          const auto chosen = scenario.track;
          std::cout << "Front end: race " << unsigned(chosen.index)
                    << " chosen after " << front_end->frames()
                    << " frames (front-end frame "
                    << front_end->front_end_frame() << "); rider "
                    << unsigned(scenario.pairing.rider) << " against "
                    << unsigned(scenario.pairing.opponent) << "\n";
          if (!(chosen == track)) {
            track = chosen;
            zoom_content = unirally::classic_race_content(content.pack, chosen);
          }
          // The pairing's palettes and ink, whatever the track.
          race_presentation = unirally::classic_race_presentation_content(
              content.pack, scenario);
          race_presentation.rider_names = front_end->rider_names();
          // NEON shows the colours the menus left (R-0068).
          if (scenario.neon_lighting)
            race_presentation.neon_menu_colours =
                front_end->race_leftover_colours();
          SDL_SetWindowTitle(
              window.get(), window_title(race_presentation.track_name).c_str());
          // A fresh race each time: after a result NOW PLAYING can choose the
          // same track again.
          zoom_state = unirally::classic_race_start(zoom_content, scenario);
          zoom_state.league_statistics.enabled = front_end->league_race();
          // With native audio the race's loading frames are waited first; an
          // idle demo's race initializes on the frame before the front end's.
          if (front_end->demo_race())
            scripted_race.start(front_end->front_end_frame() - 1U, 0);
          else
            scripted_race.start(front_end->race_initialization_frame(),
                                race_loading_remaining);
          if (front_end->local_race())
            unirally::initialize_split_cameras(zoom_state);
          if (front_end->demo_race()) {
            if (front_end->demo_split_race())
              unirally::initialize_split_cameras(zoom_state);
            else
              unirally::initialize_second_camera(zoom_state);
            zoom_state.demo_ai = true;
            zoom_state.hunter_tour =
                zoom_state.hunter_tour || front_end->hunter_races();
            // Rider 1's hints run in the demo, but never for MIKE (R-0082,
            // R-0087).
            zoom_state.opponent_hints.active = scenario.pairing.opponent != 0;
            zoom_state.pairing = scenario.pairing;
            if (zoom_state.split_screen)
              zoom_state.opponent_tier.ai_level = 0;
            demo_race_updates = 0;
            // front_end_runner's demo timeline starts with the race's setup.
            if (race_timeline)
              race_timeline << unirally::race_state_row(
                  front_end->front_end_frame() - 1U, zoom_state);
          }
          zoom_hud_state = zoom_state;
          live_presentation = unirally::app::LivePresentation{};
          waiting_front_end = std::move(front_end);
          front_end.reset();
          input.clear();
        }
      } else if (race_loading_remaining) {
        if (first_race_loading && sound_session_loaded &&
            race_loading_remaining == race_start_decision) {
          first_race_loading = false;
          if (const auto end = native_audio->first_race_session_end()) {
            const auto shift =
                static_cast<std::int32_t>(unirally::race_first_update(*end)) -
                static_cast<std::int32_t>(race_start_update + 1U);
            waiting_front_end->shift_race_start(shift);
            race_loading_remaining += static_cast<std::uint32_t>(shift);
            race_start_update += static_cast<std::uint32_t>(shift);
          }
        }
        --race_loading_remaining;
        race_loading_shown = true;
        const auto loading_track = waiting_front_end->race_track();
        const auto loading_song = waiting_front_end->race_song();
        // The front end's frame this loading frame stands for.
        waiting_front_end->race_loading_frame(
            waiting_front_end->race_initialization_frame() -
            (race_start_update - updates));
        audio_cues = unirally::race_sound::loading(
            race_start_update - updates,
            waiting_front_end->race_sound_load_timing(),
            loading_track.index, loading_song);
        // The screen is forced blank while the race loads.
        if (frame_digests)
          write_picture_digest(*race_frame, unirally::RgbFrame{});
      } else {
        race_loading_shown = false;
        const auto previous_simulation_frame = zoom_state.movement.frame;
        const bool was_paused = zoom_state.pause.selection != 0;
        const bool at_stable_result =
            zoom_state.result_updates != 0 &&
            zoom_state.result_updates ==
                unirally::stable_result_updates(zoom_state);
        zoom_hud_state = zoom_state;
        // A keyboard and an analog stick can report opposing directions that a
        // SNES pad's rocker cannot; update_zoom_zoo drops them for both tracks.
        const auto buttons = unirally::app::controller_buttons(ports[0]);
        // A race from the menus ends for them on its result load or its pause
        // menu's second choice (R-0057, R-0060); a race on its own restarts
        // from either.
        std::optional<unirally::RaceTimes> over;
        if (waiting_front_end && waiting_front_end->demo_race()) {
          unirally::update_zoom_zoo(zoom_state, buttons,
                                    unirally::app::controller_buttons(ports[1]),
                                    zoom_content);
          ++demo_race_updates;
        } else if (at_stable_result && buttons.start)
          unirally::restart_zoom_zoo(zoom_state, zoom_content);
        else if (waiting_front_end)
          over = unirally::update_race_for_menus(
              zoom_state, buttons, unirally::app::controller_buttons(ports[1]),
              zoom_content);
        else
          unirally::update_zoom_zoo(zoom_state, buttons, zoom_content);
        // Only an update fills them; a restart leaves the last update's.
        if (waiting_front_end && !(at_stable_result && buttons.start))
          waiting_front_end->update_race_cartridge(zoom_state);
        // Selector 0 is a real trick (the flat path's negative-velocity
        // rotation), so the impulse is the activity signal; the selector alone
        // would silently drop it.
        audio_cues = zoom_state.sound_cues;
        if (zoom_state.movement.opponent_ai.impulse_countdown) {
          const auto selector = zoom_state.movement.opponent_ai.trick_selector;
          ++opponent_trick_updates;
          if (selector & 6U)
            ++opponent_multi_axis_updates;
          if (selector < 8U)
            seen_selectors |= 1U << selector;
        }
        if (!was_paused && zoom_state.pause.selection &&
            (gamepad_mask &
             unirally::app::button_mask(unirally::app::LogicalButton::Start)))
          ++gamepad_pause_openings;
        if (!at_stable_result && zoom_state.result_updates &&
            zoom_state.result_updates ==
                unirally::stable_result_updates(zoom_state))
          ++results_reached;
        if (zoom_state.movement.frame < previous_simulation_frame) {
          if (gamepad_only)
            ++gamepad_only_restarts;
          if (at_stable_result)
            ++result_restarts;
          else
            ++pause_restarts;
          // Both keyboard and gamepad navigation replace all simulation/art
          // state. A physically held Start cannot immediately pause the new
          // race.
          input.clear();
          live_presentation = unirally::app::LivePresentation{};
          ++restarts;
          zoom_hud_state = zoom_state;
        } else {
          live_presentation.observe_update(zoom_hud_state, zoom_state,
                                           content.pack);
        }
        // front_end_runner's rows and pictures for this race frame (R-0110).
        if (race_frame) {
          auto &timeline =
              waiting_front_end->demo_race() || waiting_front_end->local_race()
                  ? race_timeline
                  : one_player_timeline;
          if (timeline)
            timeline << unirally::race_state_row(*race_frame, zoom_state);
          if (frame_digests)
            write_picture_digest(
                *race_frame,
                live_presentation
                    .render_race(zoom_state, zoom_hud_state, race_presentation)
                    .frame);
        }
        // The race's end for the menus: its result, or NOW PLAYING after a
        // restart (R-0057, R-0058, R-0060).
        if (waiting_front_end && waiting_front_end->demo_race() &&
            zoom_state.demo.exit_requested) {
          const auto exit_frame =
              waiting_front_end->front_end_frame() + demo_race_updates - 1U;
          waiting_front_end->return_from_demo(exit_frame,
                                              zoom_state.demo.elapsed);
          front_end = std::move(waiting_front_end);
          waiting_front_end.reset();
          input.clear();
          std::cout << "Front end: demo returned at front-end frame "
                    << front_end->front_end_frame() << '\n';
        } else if (waiting_front_end && over) {
          waiting_front_end->return_from_race(zoom_state, *over);
          race_start_update = 0;
          front_end = std::move(waiting_front_end);
          waiting_front_end.reset();
          // The runner draws the menus' first picture on the same frame.
          if (frame_digests)
            write_picture_digest(*race_frame, front_end->front_end_picture());
          // The input is kept: a button held from the race holds a one-run
          // result (`$80:C24C`) and ends a lap result at its first test
          // (`$80:B6D3`), as in the original.
          std::cout << "Front end: race returned at front-end frame "
                    << front_end->front_end_frame() << "; totals "
                    << over->player_total << '/' << over->opponent_total
                    << '\n';
        }
      }
      if (native_audio) {
        if (audio_cue_log)
          write_audio_cues(audio_cue_log, updates, audio_cues);
        sound_session_loaded = sound_session_loaded ||
                               unirally::session_load(audio_cues) != nullptr;
        native_audio->submit_frame(updates, audio_words, std::move(audio_cues),
                                   audio_stopped);
      }
      ++updates;
      redraw = true;
      if (save_file && (front_end || waiting_front_end)) {
        try {
          save_file->store(front_end ? front_end->cartridge()
                                     : waiting_front_end->cartridge());
        } catch (const std::exception &error) {
          // The default save degrades (open_save_file); a named one is an
          // error.
          if (!settings.default_save_file)
            throw;
          std::cout << "Save file: none from now on (cannot write it: "
                    << error.what() << ")\n";
          save_file.reset();
        }
      }
      if (parsed->maximum_updates != 0 && updates >= parsed->maximum_updates) {
        running = false;
        break;
      }
    }
    if (redraw && front_end) {
      draw(renderer.get(), texture.get(), front_end->frame());
      redraw = false;
    }
    if (redraw && race_loading_shown) {
      draw(renderer.get(), texture.get(), unirally::RgbFrame{});
      redraw = false;
    }
    if (redraw) {
      const auto canonical_before = unirally::serialize_zoom_zoo(zoom_state);
      const auto live_frame = live_presentation.render_race(
          zoom_state, zoom_hud_state, race_presentation);
      if (live_frame.used_pose_fallback && !reported_held_frame) {
        std::cout << "Presentation note: a rider pose outside the packed "
                     "tables holds that rider's last drawn pose.\n";
        reported_held_frame = true;
      }
      ++rendered_frames;
      if (live_frame.used_pose_fallback)
        ++pose_fallback_frames;
      if (previous_frame && previous_frame->pixels == live_frame.frame.pixels) {
        ++identical_redraws;
        ++current_identical_run;
        longest_identical_run =
            std::max(longest_identical_run, current_identical_run);
      } else {
        current_identical_run = 0;
      }
      if (previous_frame && previous_frame->pixels == live_frame.frame.pixels &&
          live_frame.used_pose_fallback &&
          !zoom_state.race.riders[0].finished) {
        ++identical_fallback_race_redraws;
        ++current_identical_fallback_race_run;
        longest_identical_fallback_race_run =
            std::max(longest_identical_fallback_race_run,
                     current_identical_fallback_race_run);
      } else {
        current_identical_fallback_race_run = 0;
      }
      if (unirally::serialize_zoom_zoo(zoom_state) != canonical_before)
        throw std::logic_error("presentation mutated canonical gameplay state");
      draw(renderer.get(), texture.get(), live_frame.frame);
      previous_frame = live_frame.frame;
      redraw = false;
    }
    if (running)
      SDL_Delay(1);
  }
  if (native_audio)
    native_audio->report();
  if (front_end)
    std::cout << "Front end: frames " << front_end->frames() << "; notices "
              << front_end->notices() << "; returns to the main menu "
              << front_end->returns_to_menu() << "; races returned "
              << front_end->races() << "; in the menus at the end, screen "
              << front_end->screen() << ", medal on the tour "
              << front_end->tour_medal() << '\n';
  std::cout << "Presentation frames: " << rendered_frames
            << "; rider-pose fallback frames: " << pose_fallback_frames
            << "; identical consecutive redraws: " << identical_redraws
            << "; longest identical run: " << longest_identical_run
            << "; identical fallback race redraws: "
            << identical_fallback_race_redraws
            << "; longest identical fallback race run: "
            << longest_identical_fallback_race_run << '\n'
            << "Live input: mapped key down/up " << mapped_key_down_events
            << '/' << mapped_key_up_events << "; nonzero updates "
            << nonzero_input_updates << "; simultaneous updates "
            << simultaneous_input_updates << "; neutral updates after input "
            << neutral_updates_after_input << "; focus losses/active clears "
            << focus_loss_events << '/' << focus_loss_nonzero_clears << '\n'
            << "Final native state: updates " << updates << "; frame "
            << state.frame << "; controller-0 mask " << last_ports[0]
            << "; player x " << state.riders[0].motion.x << "; velocity x "
            << state.riders[0].motion.velocity_x << '\n';
  if (!(track == unirally::ClassicRaceTrack::ZoomZoo)) {
    const auto shown = unirally::classic_finish_view(zoom_state);
    std::cout << race_presentation.track_name << " race phase "
              << static_cast<unsigned>(shown.phase) << "; outcome "
              << static_cast<unsigned>(shown.outcome) << '\n';
  }
  std::cout << race_presentation.track_name << " result updates "
            << zoom_state.result_updates << "; restarts " << restarts
            << "; totals " << zoom_state.race.total_times[0] << '/'
            << zoom_state.race.total_times[1] << "; stable results reached "
            << results_reached << "; restarts from result/pause "
            << result_restarts << '/' << pause_restarts << '\n';
  if (track == unirally::ClassicRaceTrack::ZoomZoo) {
    std::cout << "Opponent tricks: updates " << opponent_trick_updates
              << "; multi-axis updates " << opponent_multi_axis_updates
              << "; selectors seen";
    if (!seen_selectors)
      std::cout << " none";
    else
      for (unsigned s = 0; s < 8; ++s)
        if (seen_selectors & (1U << s))
          std::cout << ' ' << s;
    std::cout << '\n';
  }
  std::cout << "Gamepad input: connections " << gamepad_connections
            << "; port-0 button down/up " << gamepad_button_down_events << '/'
            << gamepad_button_up_events << "; buttons pressed";
  if (!gamepad_buttons_pressed)
    std::cout << " none";
  for (unsigned button = 0; button < 32; ++button)
    if (gamepad_buttons_pressed & (1U << button))
      std::cout << ' '
                << SDL_GetGamepadStringForButton(
                       static_cast<SDL_GamepadButton>(button));
  std::cout << "; nonzero updates " << gamepad_nonzero_updates
            << "; gamepad-only nonzero updates " << gamepad_only_updates
            << "; pause openings " << gamepad_pause_openings
            << "; gamepad-only restarts " << gamepad_only_restarts
            << "; removals/active clears " << gamepad_removals << '/'
            << gamepad_removal_active_clears << '\n';
  return 0;
} catch (const std::exception &error) {
  std::cerr << "Unirally launch failed: " << error.what() << '\n';
  return 1;
}
