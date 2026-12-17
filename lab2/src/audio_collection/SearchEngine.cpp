#include "audio_collection/SearchEngine.h"

#include "audio_collection/Library.h"
#include "audio_collection/SearchQuery.h"
#include "audio_collection/Track.h"

#include <cstddef>
#include <string>

namespace audio_collection {

SearchEngine::SearchEngine(const Library& library) : library_(library), last_query_("", 0, "") {
}

std::size_t SearchEngine::search(const SearchQuery& query) {
    last_query_ = query;
    ++search_count_;
    return library_.count_matching(query);
}

bool SearchEngine::last_query_matches(const Track& track) const {
    return track.matches_query(last_query_);
}

int SearchEngine::searches_done() const {
    return search_count_;
}

} // namespace audio_collection
