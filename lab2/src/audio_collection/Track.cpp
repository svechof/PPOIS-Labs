#include "audio_collection/Track.h"

#include "audio_collection/AudioFormat.h"
#include "audio_collection/Duration.h"
#include "audio_collection/Genre.h"
#include "audio_collection/SearchQuery.h"

#include <string>
#include <utility>

namespace audio_collection {

Track::Track(std::string title, Duration duration, AudioFormat format, Genre genre)
    : title_(std::move(title)), duration_(duration), format_(std::move(format)), genre_(std::move(genre)) {
}

bool Track::is_longer_than(const Duration& other) const {
    return duration_.total_seconds() > other.total_seconds();
}

int Track::estimated_size_kb() const {
    return format_.size_kb_for(duration_);
}

int Track::duration_seconds() const {
    return duration_.total_seconds();
}

bool Track::rename(const std::string& title) {
    if (title.empty() || title == title_) {
        return false;
    }
    title_ = title;
    return true;
}

bool Track::change_genre(const Genre& genre) {
    if (genre_.describe() == genre.describe()) {
        return false;
    }
    genre_ = genre;
    return true;
}

bool Track::matches_query(const SearchQuery& query) const {
    const bool title_ok = query.matches_title(title_);
    const bool genre_ok = query.matches_genre(genre_);
    const bool duration_ok = query.accepts_duration(duration_seconds());
    return title_ok && genre_ok && duration_ok;
}

} // namespace audio_collection
