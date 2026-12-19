#include "audio_collection/Library.h"

#include "audio_collection/Album.h"
#include "audio_collection/SearchQuery.h"
#include "audio_collection/detail/text_utils.h"

#include <cstddef>
#include <string>
#include <utility>

namespace audio_collection {

Library::Library(std::string name, int created_year) : name_(std::move(name)), created_year_(created_year) {
}

bool Library::add_album(const Album& album) {
    for (const Album& existing : albums_) {
        if (existing.same_title_as(album)) {
            return false;
        }
    }
    albums_.push_back(album);
    return true;
}

int Library::total_tracks() const {
    int total = 0;
    for (const Album& album : albums_) {
        total += static_cast<int>(album.track_count());
    }
    return total;
}

std::size_t Library::count_matching(const SearchQuery& query) const {
    std::size_t matches = 0;
    for (const Album& album : albums_) {
        matches += album.count_matching(query);
    }
    return matches;
}

std::size_t Library::album_count() const {
    return albums_.size();
}

bool Library::library_named(const std::string& name) const {
    return detail::equals_ignore_case(name_, name);
}

int Library::age(int current_year) const {
    if (current_year < created_year_) {
        return 0;
    }
    return current_year - created_year_;
}

} // namespace audio_collection
