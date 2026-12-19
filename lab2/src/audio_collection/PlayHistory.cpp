#include "audio_collection/PlayHistory.h"

#include "audio_collection/Duration.h"

namespace audio_collection {

PlayHistory::PlayHistory(int max_entries) : max_entries_(max_entries) {
}

bool PlayHistory::add_play(const Duration& duration) {
    if (play_count_ >= max_entries_) {
        return false;
    }
    ++play_count_;
    total_seconds_ += duration.total_seconds();
    return true;
}

bool PlayHistory::is_full() const {
    return play_count_ >= max_entries_;
}

double PlayHistory::average_play_seconds() const {
    if (play_count_ <= 0) {
        return 0.0;
    }
    return static_cast<double>(total_seconds_) / static_cast<double>(play_count_);
}

} // namespace audio_collection
