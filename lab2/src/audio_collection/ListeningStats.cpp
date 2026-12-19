#include "audio_collection/ListeningStats.h"

#include "audio_collection/detail/text_utils.h"

#include <string>
#include <utility>

namespace audio_collection {

ListeningStats::ListeningStats(std::string favorite_genre_name) : favorite_genre_name_(std::move(favorite_genre_name)) {
}

bool ListeningStats::record_listening(int minutes) {
    if (minutes <= 0) {
        return false;
    }
    total_minutes_ += minutes;
    ++total_plays_;
    return true;
}

double ListeningStats::average_minutes_per_play() const {
    if (total_plays_ <= 0) {
        return 0.0;
    }
    return static_cast<double>(total_minutes_) / static_cast<double>(total_plays_);
}

bool ListeningStats::favorite_is(const std::string& genre_name) const {
    return detail::equals_ignore_case(favorite_genre_name_, genre_name);
}

} // namespace audio_collection
