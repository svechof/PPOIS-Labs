#include "audio_collection/SmartPlaylist.h"

#include "audio_collection/detail/text_utils.h"

#include <string>
#include <utility>

namespace audio_collection {

SmartPlaylist::SmartPlaylist(std::string name, int min_stars, std::string genre_name)
    : name_(std::move(name)), min_stars_(min_stars), genre_name_(std::move(genre_name)) {
}

bool SmartPlaylist::accepts(int stars, const std::string& genre_name) const {
    const bool stars_ok = stars >= min_stars_;
    const bool genre_ok = genre_name_.empty() || detail::equals_ignore_case(genre_name_, genre_name);
    return stars_ok && genre_ok;
}

std::string SmartPlaylist::describe_rule() const {
    const std::string stars = std::to_string(min_stars_);
    const std::string genre = genre_name_.empty() ? "любой" : genre_name_;
    return name_ + ": оценка от " + stars + ", жанр " + genre;
}

} // namespace audio_collection
