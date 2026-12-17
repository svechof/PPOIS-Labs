#include "audio_collection/PlaybackSession.h"

#include "audio_collection/Duration.h"

namespace audio_collection {
namespace {

constexpr int kEveningStartMinute = 18 * 60;

} // namespace

PlaybackSession::PlaybackSession(int started_at_minute) : started_at_minute_(started_at_minute) {
}

void PlaybackSession::record_play(const Duration& duration) {
    ++tracks_played_;
    total_seconds_ += duration.total_seconds();
}

double PlaybackSession::average_track_seconds() const {
    if (tracks_played_ <= 0) {
        return 0.0;
    }
    return static_cast<double>(total_seconds_) / static_cast<double>(tracks_played_);
}

bool PlaybackSession::starts_in_evening() const {
    return started_at_minute_ >= kEveningStartMinute;
}

} // namespace audio_collection
