#include "audio_collection/Lyrics.h"

#include "audio_collection/Track.h"
#include "audio_collection/detail/text_utils.h"

#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr int kSecondsPerWord = 1;

} // namespace

Lyrics::Lyrics(std::string text, const Track& track, std::string language)
    : track_(track), text_(std::move(text)), language_(std::move(language)) {
}

int Lyrics::word_count() const {
    return detail::count_words(text_);
}

bool Lyrics::contains_word(const std::string& word) const {
    return detail::contains_word(text_, word);
}

bool Lyrics::fits_track_duration() const {
    const int estimated_seconds = word_count() * kSecondsPerWord;
    return estimated_seconds <= track_.duration_seconds();
}

bool Lyrics::is_in_language(const std::string& language) const {
    return detail::equals_ignore_case(language_, language);
}

} // namespace audio_collection
