#include "audio_collection/exceptions/InvalidVolumeException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

std::string build_message(int volume) {
    return "Invalid volume: " + std::to_string(volume) + " (allowed: 0..100)";
}

} // namespace

InvalidVolumeException::InvalidVolumeException(int volume) : AudioCollectionException(build_message(volume)) {
}

} // namespace audio_collection
