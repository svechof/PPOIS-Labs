#include "audio_collection/WishlistItem.h"

#include "audio_collection/detail/text_utils.h"

#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr int kUrgentPriority = 2;
constexpr int kFullPercent = 100;

} // namespace

WishlistItem::WishlistItem(int price, std::string album_title, int priority)
    : album_title_(std::move(album_title)), price_(price), priority_(priority) {
}

bool WishlistItem::is_urgent() const {
    return priority_ <= kUrgentPriority;
}

bool WishlistItem::apply_discount(int percent) {
    if (percent <= 0 || percent >= kFullPercent) {
        return false;
    }
    price_ -= (price_ * percent) / kFullPercent;
    return true;
}

bool WishlistItem::is_for_album(const std::string& album_title) const {
    return detail::equals_ignore_case(album_title_, album_title);
}

bool WishlistItem::same_album_as(const WishlistItem& other) const {
    return detail::equals_ignore_case(album_title_, other.album_title_);
}

int WishlistItem::current_price() const {
    return price_;
}

} // namespace audio_collection
