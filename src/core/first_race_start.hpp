#pragma once
#include "audio_cue.hpp"
#include "title_menu_audio.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace unirally {
// When the first race after power-on starts (R-0120, D-0010). The original starts a race on the
// frame after its sound session ends, and how long the session takes depends on where the running
// sound driver stands when it is asked to stop: the same menus walked a frame later can start the
// race a frame sooner. Up to the first session after the title's, native's sound model follows the
// original closely enough to say which frame that is. Every later session follows scenes whose
// sound commands are only placed by frame (D-0010), so those races keep the measured table
// (`race_loading_frames`).

// The frame of the race's first update, from the CPU clock its session's last poll ends at.
std::uint32_t race_first_update(std::uint64_t session_end);

// How many frames later than the measured table a race starts, when the table initializes it on
// `measured_initialization` (its first update is the next frame). 0 for an end that belongs to no
// such start.
std::int32_t first_race_start_shift(std::uint64_t session_end,
                                    std::uint32_t measured_initialization);

// What the front end did on each frame from power-on: the pads it read and the sound work it
// reported.
struct FrontEndSoundFrame {
    std::array<std::uint16_t, 2> pads{};
    AudioCueList cues;
};

// The clock the first race's sound session ends at. `frames` runs from power-on through the frame
// with the session's load cue; `cartridge` is the saved cartridge RAM the boot finds, if any.
// Empty when `frames` holds no such session: another came first, or the menus left another way.
std::optional<std::uint64_t>
first_race_session_end(const TitleMenuAudioContent& content,
                       const std::optional<std::array<std::uint8_t, 8192>>& cartridge,
                       std::span<const FrontEndSoundFrame> frames);

// The first session's load cue among a frame's cues, if there is one.
const AudioCue* session_load(std::span<const AudioCue> cues);
} // namespace unirally
