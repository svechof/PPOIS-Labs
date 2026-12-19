#include "audio_collection/exceptions/InvalidPlaylistEntryException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

std::string build_message(int position) {
    return "Invalid playlist position: " + std::to_string(position) + " (must be at least 1)";
}

} // namespace

InvalidPlaylistEntryException::InvalidPlaylistEntryException(int position)
    : AudioCollectionException(build_message(position)) {
}

} // namespace audio_collection
