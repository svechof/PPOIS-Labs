#include "audio_collection/exceptions/SubscriptionExpiredException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

constexpr const char* kMessage = "Subscription has expired: no paid months";

} // namespace

SubscriptionExpiredException::SubscriptionExpiredException() : AudioCollectionException(kMessage) {
}

} // namespace audio_collection
