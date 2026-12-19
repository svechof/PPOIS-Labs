#include "audio_collection/Rating.h"

#include "audio_collection/Track.h"
#include "audio_collection/exceptions/InvalidRatingException.h"

#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr int kMinStars = 1;
constexpr int kMaxStars = 5;
constexpr int kPositiveStars = 4;

} // namespace

Rating::Rating(const Track& track, int stars, std::string comment)
    : track_(track), stars_(stars), comment_(std::move(comment)) {
    if (stars < kMinStars || stars > kMaxStars) {
        throw InvalidRatingException(stars);
    }
}

bool Rating::is_positive() const {
    return stars_ >= kPositiveStars;
}

bool Rating::change_stars(int delta) {
    const int updated = stars_ + delta;
    if (updated < kMinStars || updated > kMaxStars) {
        throw InvalidRatingException(updated);
    }
    if (updated == stars_) {
        return false;
    }
    stars_ = updated;
    return true;
}

bool Rating::is_higher_than(const Rating& other) const {
    const bool same_track = &track_ == &other.track_;
    return same_track && (stars_ > other.stars_);
}

bool Rating::has_comment() const {
    return !comment_.empty();
}

} // namespace audio_collection
