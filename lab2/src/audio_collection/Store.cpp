#include "audio_collection/Store.h"

#include "audio_collection/Album.h"
#include "audio_collection/detail/text_utils.h"

#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr double kTrustedScore = 4.0;

} // namespace

Store::Store(std::string name, double review_score, std::string country)
    : name_(std::move(name)), country_(std::move(country)), review_score_(review_score) {
}

bool Store::add_album(const Album& album) {
    for (const Album& existing : catalog_) {
        if (existing.same_title_as(album)) {
            return false;
        }
    }
    catalog_.push_back(album);
    return true;
}

const Album* Store::find_album(const std::string& title) const {
    for (const Album& album : catalog_) {
        if (album.matches_title(title)) {
            return &album;
        }
    }
    return nullptr;
}

bool Store::trusted_in(const std::string& country) const {
    return detail::equals_ignore_case(country_, country) && review_score_ >= kTrustedScore;
}

bool Store::matches_name(const std::string& name) const {
    return detail::equals_ignore_case(name_, name);
}

} // namespace audio_collection
