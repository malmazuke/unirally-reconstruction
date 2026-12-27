#include "first_race_start.hpp"

#include <algorithm>
#include <cstdlib>

namespace unirally {
namespace {
// From the session's last poll (`$83:CBF2`) to the race's first frame wait (`$00:8587`): the rest
// of the race's setup. Measured at 5,538 to 5,594 clocks on the ordinary tours; HUNTER's skips
// about 380 of them, less than the model's own error.
constexpr std::uint64_t race_setup_tail = 5554;

// A start the model puts further than this from the measured one is not a session's jitter: every
// timing measured is within 1 frame.
constexpr std::int32_t largest_start_shift = 2;

class RecordedPads final : public AudioControllerSource {
public:
    explicit RecordedPads(std::span<const FrontEndSoundFrame> frames) : frames_(frames) {}
    // Pads read after the last recorded frame are released: only an upload runs that far, and it
    // does not look at them.
    std::uint16_t controller_word(std::uint64_t cpu_ticks, unsigned port) override {
        const auto frame = cpu_ticks / title_menu_audio_frame_clocks + 1;
        return frame < frames_.size() ? rocker_pad_word(frames_[frame].pads.at(port))
                                      : std::uint16_t{0};
    }

private:
    std::span<const FrontEndSoundFrame> frames_;
};

// The title and the main menu, until a choice leaves them.
AudioCpuMenuAction leave_main_menu(NativeTitleMenuAudio& audio) {
    audio.initialize_title();
    while (audio.phase() == TitleMenuAudioPhase::title_hold) audio.title_frame();
    audio.reveal_menu();
    auto action = AudioCpuMenuAction::waiting;
    while (action == AudioCpuMenuAction::waiting) action = audio.menu_frame();
    return action;
}
} // namespace

std::uint32_t race_first_update(std::uint64_t session_end) {
    // The setup's tail ends in some frame; the race's first update is the next one.
    return title_menu_audio_frame(session_end + race_setup_tail) + 1;
}

std::int32_t first_race_start_shift(std::uint64_t session_end,
                                    std::uint32_t measured_initialization) {
    const auto shift = static_cast<std::int32_t>(race_first_update(session_end))
                     - static_cast<std::int32_t>(measured_initialization + 1U);
    return std::abs(shift) <= largest_start_shift ? shift : 0;
}

const AudioCue* session_load(std::span<const AudioCue> cues) {
    const auto load = std::find_if(cues.begin(), cues.end(), [](const AudioCue& cue) {
        return cue.kind == AudioCueKind::load;
    });
    return load == cues.end() ? nullptr : &*load;
}

std::optional<std::uint64_t>
first_race_session_end(const TitleMenuAudioContent& content,
                       const std::optional<std::array<std::uint8_t, 8192>>& cartridge,
                       std::span<const FrontEndSoundFrame> frames) {
    const auto first_load = std::find_if(frames.begin(), frames.end(), [](const auto& frame) {
        return session_load(frame.cues) != nullptr;
    });
    if (first_load == frames.end()
        || session_load(first_load->cues)->load != AudioSessionLoad::race)
        return {};
    RecordedPads pads(frames);
    NativeTitleMenuAudio audio(content, pads);
    audio.skip_sample_output();
    if (cartridge) audio.insert_cartridge(*cartridge);
    // HUNTER's credits end in the title's session again, so no first race follows them.
    if (leave_main_menu(audio) != AudioCpuMenuAction::selected) return {};
    const auto load_frame = static_cast<std::uint32_t>(first_load - frames.begin());
    for (auto frame = title_menu_audio_frame(audio.cpu_ticks()); frame <= load_frame; ++frame)
        audio.cue_frame(frame, frames[frame].cues);
    return audio.cpu_ticks();
}
} // namespace unirally
