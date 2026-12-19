#include "audio_collection/Review.h"

#include "audio_collection/Album.h"
#include "audio_collection/detail/text_utils.h"

#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr int kLongReviewWords = 30;

} // namespace

Review::Review(std::string author, const Album& album, std::string text)
    : author_(std::move(author)), album_(album), text_(std::move(text)) {
}

int Review::word_count() const {
    return detail::count_words(text_);
}

bool Review::is_long() const {
    return word_count() >= kLongReviewWords;
}

bool Review::is_review_of(const Album& album, const std::string& author) const {
    return (&album_ == &album) && detail::equals_ignore_case(author_, author);
}

} // namespace audio_collection
