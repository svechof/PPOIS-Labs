#include "audio_collection/FormatConverter.h"

#include "audio_collection/Duration.h"
#include "audio_collection/detail/text_utils.h"
#include "audio_collection/exceptions/InvalidBitrateException.h"
#include "audio_collection/exceptions/UnsupportedFormatException.h"

#include <algorithm>
#include <initializer_list>
#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr long long kBitsPerKilobit = 1000;
constexpr long long kBitsPerByte = 8;

bool is_supported_format(const std::string& format_name) {
    const std::initializer_list<const char*> supported = {"mp3", "flac", "wav", "aac", "ogg"};
    return std::any_of(supported.begin(), supported.end(), [&format_name](const char* candidate) {
        return detail::equals_ignore_case(format_name, candidate);
    });
}

} // namespace

FormatConverter::FormatConverter(std::string target_format_name, int target_bitrate_kbps)
    : target_format_name_(std::move(target_format_name)), target_bitrate_kbps_(target_bitrate_kbps) {
    if (!is_supported_format(target_format_name_)) {
        throw UnsupportedFormatException(target_format_name_);
    }
    if (target_bitrate_kbps <= 0) {
        throw InvalidBitrateException(target_bitrate_kbps);
    }
}

long long FormatConverter::estimate_size_bytes(const Duration& duration) const {
    const auto seconds = static_cast<long long>(duration.total_seconds());
    const long long total_bits = (seconds * static_cast<long long>(target_bitrate_kbps_)) * kBitsPerKilobit;
    return total_bits / kBitsPerByte;
}

bool FormatConverter::register_conversion(int files) {
    if (files <= 0) {
        return false;
    }
    converted_count_ += files;
    return true;
}

bool FormatConverter::targets_format(const std::string& format_name) const {
    return detail::equals_ignore_case(target_format_name_, format_name);
}

} // namespace audio_collection
