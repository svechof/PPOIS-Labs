#include "audio_collection/exceptions/InvalidBookmarkException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

std::string build_message(int position_seconds) {
    return "Invalid bookmark position: " + std::to_string(position_seconds) + " s (must be non-negative)";
}

} // namespace

InvalidBookmarkException::InvalidBookmarkException(int position_seconds)
    : AudioCollectionException(build_message(position_seconds)) {
}

} // namespace audio_collection
