#include "audio_collection/exceptions/EmptyQueueException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

constexpr const char* kMessage = "Playback queue is empty";

} // namespace

EmptyQueueException::EmptyQueueException() : AudioCollectionException(kMessage) {
}

} // namespace audio_collection
