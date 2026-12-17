#include "audio_collection/exceptions/ImportFailedException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

constexpr const char* kMessage = "Import failed: no files were imported";

} // namespace

ImportFailedException::ImportFailedException() : AudioCollectionException(kMessage) {
}

} // namespace audio_collection
