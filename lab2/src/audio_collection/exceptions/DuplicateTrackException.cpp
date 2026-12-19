#include "audio_collection/exceptions/DuplicateTrackException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

constexpr const char* kMessage = "Track is already present in the album";

} // namespace

DuplicateTrackException::DuplicateTrackException() : AudioCollectionException(kMessage) {
}

} // namespace audio_collection
