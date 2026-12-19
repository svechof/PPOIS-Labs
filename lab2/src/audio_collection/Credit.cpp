#include "audio_collection/Credit.h"

#include "audio_collection/detail/text_utils.h"

#include <stdexcept>
#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr int kMinRoyaltyPercent = 0;
constexpr int kMaxRoyaltyPercent = 100;

} // namespace
namespace {

constexpr double kPercentDivisor = 100.0;

} // namespace

Credit::Credit(std::string person_name, int royalty_percent, std::string role)
    : person_name_(std::move(person_name)), role_(std::move(role)), royalty_percent_(royalty_percent) {
    if (royalty_percent_ < kMinRoyaltyPercent || royalty_percent_ > kMaxRoyaltyPercent) {
        throw std::invalid_argument("Процент роялти должен быть в диапазоне 0..100");
    }
}

bool Credit::is_performer() const {
    const bool english_role = detail::equals_ignore_case(role_, "performer");
    const bool russian_role = detail::equals_ignore_case(role_, "исполнитель");
    return english_role || russian_role;
}

double Credit::royalty_for(double amount) const {
    if (amount <= 0.0) {
        return 0.0;
    }
    return (amount * royalty_percent_) / kPercentDivisor;
}

std::string Credit::credit_line() const {
    return person_name_ + " (" + role_ + ")";
}

} // namespace audio_collection
