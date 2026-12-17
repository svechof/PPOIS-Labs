#include "audio_collection/Duration.h"

#include "audio_collection/exceptions/InvalidDurationException.h"

namespace audio_collection {
namespace {

constexpr int kSecondsPerMinute = 60;
constexpr int kMaxSeconds = 59;

} // namespace

Duration::Duration(int minutes, int seconds) : minutes_(minutes), seconds_(seconds) {
    if (minutes < 0 || seconds < 0 || seconds > kMaxSeconds) {
        throw InvalidDurationException(minutes, seconds);
    }
}

int Duration::total_seconds() const {
    return (minutes_ * kSecondsPerMinute) + seconds_;
}

Duration Duration::plus(const Duration& other) const {
    const int total = total_seconds() + other.total_seconds();
    return {total / kSecondsPerMinute, total % kSecondsPerMinute};
}

} // namespace audio_collection
