#include "audio_collection/Subscription.h"

#include "audio_collection/detail/text_utils.h"
#include "audio_collection/exceptions/SubscriptionExpiredException.h"

#include <stdexcept>
#include <string>
#include <utility>

namespace audio_collection {

Subscription::Subscription(int monthly_price, std::string plan_name, int paid_months)
    : plan_name_(std::move(plan_name)), monthly_price_(monthly_price), paid_months_(paid_months) {
    if (monthly_price_ < 0 || paid_months_ < 0) {
        throw std::invalid_argument("Цена и число оплаченных месяцев не могут быть отрицательными");
    }
}

int Subscription::total_paid() const {
    if (paid_months_ <= 0) {
        throw SubscriptionExpiredException();
    }
    return monthly_price_ * paid_months_;
}

bool Subscription::renew(int months) {
    if (months <= 0) {
        return false;
    }
    paid_months_ += months;
    return true;
}

bool Subscription::is_plan(const std::string& plan_name) const {
    return detail::equals_ignore_case(plan_name_, plan_name);
}

} // namespace audio_collection
