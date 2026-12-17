#include "audio_collection/exceptions/TrackNotFoundException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

constexpr const char* kMessage = "No next track in the playback queue";

} // namespace

TrackNotFoundException::TrackNotFoundException() : AudioCollectionException(kMessage) {
}

} // namespace audio_collection
