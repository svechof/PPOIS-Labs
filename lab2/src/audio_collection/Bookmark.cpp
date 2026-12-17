#include "audio_collection/Bookmark.h"

#include "audio_collection/exceptions/InvalidBookmarkException.h"

#include <string>
#include <utility>

namespace audio_collection {

Bookmark::Bookmark(std::string label, int position_seconds, std::string note)
    : label_(std::move(label)), position_seconds_(position_seconds), note_(std::move(note)) {
    if (position_seconds < 0) {
        throw InvalidBookmarkException(position_seconds);
    }
}

bool Bookmark::is_near(const Bookmark& other, int tolerance_seconds) const {
    if (tolerance_seconds < 0) {
        return false;
    }
    const int raw_difference = position_seconds_ - other.position_seconds_;
    const int difference = raw_difference < 0 ? -raw_difference : raw_difference;
    return difference <= tolerance_seconds;
}

bool Bookmark::update_position(int position_seconds) {
    if (position_seconds < 0) {
        throw InvalidBookmarkException(position_seconds);
    }
    if (position_seconds == position_seconds_) {
        return false;
    }
    position_seconds_ = position_seconds;
    return true;
}

std::string Bookmark::caption() const {
    if (note_.empty()) {
        return label_;
    }
    return label_ + " — " + note_;
}

} // namespace audio_collection
