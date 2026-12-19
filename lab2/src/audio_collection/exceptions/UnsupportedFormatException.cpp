#include "audio_collection/exceptions/UnsupportedFormatException.h"

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {
namespace {

std::string build_message(const std::string& format_name) {
    return "Unsupported audio format: " + format_name;
}

} // namespace

UnsupportedFormatException::UnsupportedFormatException(const std::string& format_name)
    : AudioCollectionException(build_message(format_name)) {
}

} // namespace audio_collection
