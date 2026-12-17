#include "audio_collection/Album.h"

#include "audio_collection/Artist.h"
#include "audio_collection/SearchQuery.h"
#include "audio_collection/Track.h"
#include "audio_collection/detail/text_utils.h"
#include "audio_collection/exceptions/DuplicateTrackException.h"

#include <cstddef>
#include <string>
#include <utility>

namespace audio_collection {

Album::Album(std::string title, int release_year, Artist artist)
    : title_(std::move(title)), release_year_(release_year), artist_(std::move(artist)) {
}

void Album::add_track(const Track& track) {
    for (const Track* existing : tracks_) {
        if (existing == &track) {
            throw DuplicateTrackException();
        }
    }
    tracks_.push_back(&track);
}

int Album::total_duration() const {
    int total = 0;
    for (const Track* track : tracks_) {
        total += track->duration_seconds();
    }
    return total;
}

std::size_t Album::track_count() const {
    return tracks_.size();
}

std::size_t Album::count_matching(const SearchQuery& query) const {
    std::size_t matches = 0;
    for (const Track* track : tracks_) {
        if (track->matches_query(query)) {
            ++matches;
        }
    }
    return matches;
}

bool Album::matches_title(const std::string& title) const {
    return detail::equals_ignore_case(title_, title);
}

bool Album::same_title_as(const Album& other) const {
    return title_ == other.title_;
}

std::string Album::album_info(int current_year) const {
    const std::string years = std::to_string(artist_.career_years(current_year));
    const std::string year = std::to_string(release_year_);
    return title_ + " (" + year + "), исполнитель в музыке " + years + " лет";
}

} // namespace audio_collection
