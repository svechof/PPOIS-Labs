#include "audio_collection/PlaybackQueue.h"

#include "audio_collection/Track.h"
#include "audio_collection/exceptions/EmptyQueueException.h"
#include "audio_collection/exceptions/TrackNotFoundException.h"

#include <cstddef>

namespace audio_collection {

PlaybackQueue::PlaybackQueue(bool repeat_enabled) : repeat_enabled_(repeat_enabled) {
}

void PlaybackQueue::enqueue(const Track& track) {
    tracks_.push_back(&track);
}

const Track& PlaybackQueue::next() {
    if (tracks_.empty()) {
        throw EmptyQueueException();
    }
    const int count = static_cast<int>(tracks_.size());
    int next_index = current_index_ + 1;
    if (next_index >= count) {
        if (!repeat_enabled_) {
            throw TrackNotFoundException();
        }
        next_index = 0;
    }
    current_index_ = next_index;
    const auto index = static_cast<std::size_t>(current_index_);
    return *tracks_[index];
}

bool PlaybackQueue::has_next() const {
    if (tracks_.empty()) {
        return false;
    }
    const int count = static_cast<int>(tracks_.size());
    return ((current_index_ + 1) < count) || repeat_enabled_;
}

} // namespace audio_collection
