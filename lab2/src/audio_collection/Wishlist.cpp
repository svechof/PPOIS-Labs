#include "audio_collection/Wishlist.h"

#include "audio_collection/WishlistItem.h"

#include <string>
#include <utility>

namespace audio_collection {

Wishlist::Wishlist(std::string owner_name, int created_year)
    : owner_name_(std::move(owner_name)), created_year_(created_year) {
}

bool Wishlist::add_item(const WishlistItem& item) {
    for (const WishlistItem& existing : items_) {
        if (existing.same_album_as(item)) {
            return false;
        }
    }
    items_.push_back(item);
    return true;
}

int Wishlist::total_price() const {
    int total = 0;
    for (const WishlistItem& item : items_) {
        total += item.current_price();
    }
    return total;
}

std::string Wishlist::wishlist_info() const {
    const std::string count = std::to_string(items_.size());
    return owner_name_ + " (" + std::to_string(created_year_) + "), желаний: " + count;
}

} // namespace audio_collection
