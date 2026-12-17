#include "audio_collection/exceptions/InvalidRatingException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

std::string build_message(int stars) {
    return "Invalid rating: " + std::to_string(stars) + " (allowed: 1..5)";
}

} // namespace

InvalidRatingException::InvalidRatingException(int stars) : AudioCollectionException(build_message(stars)) {
}

} // namespace audio_collection
