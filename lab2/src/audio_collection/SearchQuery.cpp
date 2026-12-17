#include "audio_collection/SearchQuery.h"

#include "audio_collection/Genre.h"
#include "audio_collection/detail/text_utils.h"

#include <string>
#include <utility>

namespace audio_collection {

SearchQuery::SearchQuery(std::string text, int min_duration_seconds, std::string genre_name)
    : text_(std::move(text)), genre_name_(std::move(genre_name)), min_duration_seconds_(min_duration_seconds) {
}

bool SearchQuery::is_empty() const {
    return text_.empty() && genre_name_.empty() && min_duration_seconds_ <= 0;
}

bool SearchQuery::matches_title(const std::string& title) const {
    if (text_.empty()) {
        return true;
    }
    return detail::contains_ignore_case(title, text_);
}

bool SearchQuery::matches_genre(const Genre& genre) const {
    if (genre_name_.empty()) {
        return true;
    }
    return genre.matches_name(genre_name_);
}

bool SearchQuery::accepts_duration(int duration_seconds) const {
    return duration_seconds >= min_duration_seconds_;
}

} // namespace audio_collection
