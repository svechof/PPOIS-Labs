#include "audio_collection/exceptions/AudioCollectionException.h"

#include <stdexcept>
#include <string>

namespace audio_collection {

AudioCollectionException::AudioCollectionException(const std::string& message) : std::runtime_error(message) {
}

} // namespace audio_collection
