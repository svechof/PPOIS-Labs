#include "audio_collection/exceptions/InvalidDurationException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

std::string build_message(int minutes, int seconds) {
    return "Invalid duration: " + std::to_string(minutes) + " min " + std::to_string(seconds) +
           " s (minutes must be non-negative, seconds must be in 0..59)";
}

} // namespace

InvalidDurationException::InvalidDurationException(int minutes, int seconds)
    : AudioCollectionException(build_message(minutes, seconds)) {
}

} // namespace audio_collection
