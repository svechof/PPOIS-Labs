#include "audio_collection/exceptions/InvalidBitrateException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

std::string build_message(int bitrate_kbps) {
    return "Invalid bitrate: " + std::to_string(bitrate_kbps) + " kbps (must be positive)";
}

} // namespace

InvalidBitrateException::InvalidBitrateException(int bitrate_kbps)
    : AudioCollectionException(build_message(bitrate_kbps)) {
}

} // namespace audio_collection
