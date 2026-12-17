#include "audio_collection/exceptions/InsufficientStorageException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

constexpr const char* kMessage = "Not enough free space on the storage device";

} // namespace

InsufficientStorageException::InsufficientStorageException() : AudioCollectionException(kMessage) {
}

} // namespace audio_collection
