#include "audio_collection/exceptions/PurchaseFailedException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

std::string build_message(int price) {
    return "Purchase failed: invalid price " + std::to_string(price) + " (must be non-negative)";
}

} // namespace

PurchaseFailedException::PurchaseFailedException(int price) : AudioCollectionException(build_message(price)) {
}

} // namespace audio_collection
