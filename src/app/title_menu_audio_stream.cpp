#include "title_menu_audio_stream.hpp"
#include "first_race_start.hpp"
#include <algorithm>
#include <stdexcept>

namespace unirally::app {
namespace {
struct StreamStopped {};
}
TitleMenuAudioStream::TitleMenuAudioStream(
    const ClassicContentPack& pack, std::uint32_t output_rate,
    const std::optional<std::array<std::uint8_t, 8192>>& cartridge)
    : content_(title_menu_audio_content(pack)), output_rate_(output_rate),
      playback_(content_, *this, output_rate) {
    if (cartridge) playback_.native().insert_cartridge(*cartridge);
    producer_ = std::thread([this] { run(); });
}
TitleMenuAudioStream::~TitleMenuAudioStream() {
    {
        std::lock_guard lock(input_mutex_);
        stopping_ = true;
    }
    available_.notify_all();
    if (producer_.joinable()) producer_.join();
}
void TitleMenuAudioStream::submit_frame(std::uint32_t frame, std::array<std::uint16_t, 2> words,
                                        AudioCueList cues, bool stop) {
    {
        std::lock_guard lock(input_mutex_);
        if (frame != frames_.size())
            throw std::invalid_argument("audio controller frames must be consecutive");
        // Same physical rocker policy as the original pad and native frontend.
        for (auto& word : words) {
            if ((word & 0x0c00) == 0x0c00) word &= 0xf3ff;
            if ((word & 0x0300) == 0x0300) word &= 0xfcff;
        }
        frames_.push_back({words, std::move(cues), stop});
    }
    available_.notify_all();
    check_failure();
}
std::uint16_t TitleMenuAudioStream::controller_word(std::uint64_t ticks, unsigned port) {
    // Past the menus nothing the producer runs looks at the pads, so an upload need not wait for
    // the frames it spans.
    if (menus_left_) return 0;
    const auto frame = ticks / title_menu_audio_frame_clocks + 1;
    std::unique_lock lock(input_mutex_);
    available_.wait(lock, [&] { return stopping_ || frame < frames_.size(); });
    if (stopping_) throw StreamStopped{};
    return frames_.at(static_cast<std::size_t>(frame)).words.at(port);
}
AudioLateDrop TitleMenuAudioStream::trim_late_output(std::uint32_t frame, std::size_t ceiling,
                                                     std::size_t keep) {
    constexpr std::uint64_t frame_clocks = 425568, master_clock = 21281370; // PAL
    if (frame == 0) return {};
    const auto due = (std::uint64_t{frame} - 1) * frame_clocks * output_rate_ / master_clock;
    return playback_.drop_late_output(due, ceiling, keep);
}
std::vector<std::int16_t> TitleMenuAudioStream::take_pairs(std::size_t maximum) {
    return playback_.take_pairs(maximum);
}
std::uint64_t TitleMenuAudioStream::source_pairs() {
    return playback_.source_pairs();
}
std::uint64_t TitleMenuAudioStream::delivered_pairs() {
    return playback_.delivered_pairs();
}
void TitleMenuAudioStream::check_failure() {
    std::exception_ptr failure;
    {
        std::lock_guard lock(input_mutex_);
        failure = failure_;
    }
    if (failure) std::rethrow_exception(failure);
}
AudioCpuMenuAction TitleMenuAudioStream::run_menu() {
    auto& native = playback_.native();
    for (;;) {
        const auto before = native.menu_selection();
        const auto action = native.menu_frame();
        if (native.menu_selection() != before) ++navigation_count_;
        if (action != AudioCpuMenuAction::waiting) return action;
    }
}
void TitleMenuAudioStream::run_hunter() {
    auto& native = playback_.native();
    while (native.hunter_entry_frame()) {}
    native.hunter_first_fade();
    native.hunter_reveal_first_page();
    while (native.hunter_page_wait_frame()) {}
    native.hunter_reveal_second_page();
    while (native.hunter_timed_wait_frame()) {}
    native.hunter_prepare_credits();
    native.hunter_build_first_pose();
    native.hunter_build_second_pose();
    native.hunter_finish_credits_setup();
    while (native.hunter_credits_frame()) {}
    native.hunter_finish_credits();
    native.restart_title();
    while (native.phase() == TitleMenuAudioPhase::warm_title_hold) native.title_frame();
    native.reveal_menu();
    ++restart_count_;
}
// D-0010: from the 1P exit's frame on, run each frame's reported queue work. Production stops
// (silence) where the game reports a scene outside the recovered sound domain.
void TitleMenuAudioStream::run_cued() {
    auto& native = playback_.native();
    menus_left_ = true;
    auto frame = title_menu_audio_frame(native.cpu_ticks());
    for (;; ++frame) {
        FrameInput input;
        {
            std::unique_lock lock(input_mutex_);
            available_.wait(lock, [&] { return stopping_ || frame < frames_.size(); });
            if (stopping_) throw StreamStopped{};
            input = frames_.at(frame);
        }
        // A pack before v39 has no idle demo set: its demo is silent (R-0096).
        const bool demo_load = std::any_of(input.cues.begin(), input.cues.end(), [](const auto& cue) {
            return cue.kind == AudioCueKind::load && cue.load == AudioSessionLoad::demo;
        });
        if (input.stop || (demo_load && !content_.has_demo_set())) {
            cued_stopped_ = true;
            return;
        }
        native.cue_frame(frame, input.cues);
        ++cued_frames_;
        if (const auto* load = session_load(input.cues))
            pass_first_session(load->load == AudioSessionLoad::race
                                   ? std::optional(native.cpu_ticks())
                                   : std::nullopt);
    }
}
void TitleMenuAudioStream::pass_first_session(std::optional<std::uint64_t> race_end) {
    {
        std::lock_guard lock(input_mutex_);
        if (first_session_passed_) return;
        first_session_passed_ = true;
        first_race_session_end_ = race_end;
    }
    first_session_.notify_all();
}
std::optional<std::uint64_t> TitleMenuAudioStream::first_race_session_end() {
    std::unique_lock lock(input_mutex_);
    first_session_.wait(lock, [&] { return first_session_passed_; });
    return first_race_session_end_;
}
void TitleMenuAudioStream::run() {
    try {
        auto& native = playback_.native();
        native.initialize_title();
        while (native.phase() == TitleMenuAudioPhase::title_hold) native.title_frame();
        native.reveal_menu();
        for (;;) {
            const auto action = run_menu();
            // Any of the main menu's entries (1P, 2P, VS, LEAGUE, OPTIONS), the WIPE RAM
            // code or the idle demo: from its exit the game reports every frame's sound work
            // (D-0010, MODE-AUDIO, WIPE-RAM, DEMO-AUDIO).
            const bool reported = action == AudioCpuMenuAction::selected
                               || action == AudioCpuMenuAction::wipe_ram
                               || (action == AudioCpuMenuAction::attract
                                   && content_.has_demo_set());
            if (reported && content_.has_race_set()) {
                run_cued();
                break;
            }
            // Production stops where the game's sound is not recovered: the idle demo with a pack
            // before v39 (R-0096), or a race set missing.
            if (action != AudioCpuMenuAction::hunter) {
                cued_stopped_ = true;
                break;
            }
            run_hunter();
        }
    } catch (const StreamStopped&) {
    } catch (...) {
        std::lock_guard lock(input_mutex_);
        failure_ = std::current_exception();
    }
    pass_first_session({}); // whichever way production ended, nobody waits for it
}
} // namespace unirally::app
