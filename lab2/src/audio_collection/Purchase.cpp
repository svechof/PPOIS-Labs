#include "audio_collection/Purchase.h"

#include "audio_collection/Album.h"
#include "audio_collection/Store.h"
#include "audio_collection/exceptions/PurchaseFailedException.h"

namespace audio_collection {
namespace {

constexpr int kExpensivePrice = 1500;
constexpr int kFullPercent = 100;

} // namespace

Purchase::Purchase(const Store& store, const Album& album, int price_paid)
    : store_(store), album_(album), price_paid_(price_paid) {
    if (price_paid < 0) {
        throw PurchaseFailedException(price_paid);
    }
}

bool Purchase::is_expensive() const {
    return price_paid_ > kExpensivePrice;
}

bool Purchase::is_purchase_of(const Store& store, const Album& album) const {
    return (&store_ == &store) && (&album_ == &album);
}

int Purchase::refund_amount(int percent) const {
    if (percent <= 0 || percent > kFullPercent) {
        return 0;
    }
    return (price_paid_ * percent) / kFullPercent;
}

} // namespace audio_collection
