#include "audio_collection/AudioFormat.h"

#include "audio_collection/Duration.h"
#include "audio_collection/exceptions/InvalidBitrateException.h"

#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr long long kBitsPerKilobit = 1000;
constexpr long long kBitsPerByte = 8;
constexpr long long kBytesPerKilobyte = 1024;
constexpr int kHighQualityBitrateKbps = 320;

} // namespace

AudioFormat::AudioFormat(std::string name, int bitrate_kbps, bool lossless)
    : name_(std::move(name)), bitrate_kbps_(bitrate_kbps), lossless_(lossless) {
    if (bitrate_kbps <= 0) {
        throw InvalidBitrateException(bitrate_kbps);
    }
}

int AudioFormat::size_kb_for(const Duration& duration) const {
    const auto seconds = static_cast<long long>(duration.total_seconds());
    const long long total_bits = (seconds * static_cast<long long>(bitrate_kbps_)) * kBitsPerKilobit;
    const long long total_bytes = total_bits / kBitsPerByte;
    const long long kilobytes = ((total_bytes + kBytesPerKilobyte) - 1) / kBytesPerKilobyte;
    return static_cast<int>(kilobytes);
}

std::string AudioFormat::summary() const {
    const bool high_quality = lossless_ || (bitrate_kbps_ >= kHighQualityBitrateKbps);
    const std::string quality = high_quality ? "high quality" : "standard quality";
    const std::string compression = lossless_ ? "lossless" : "lossy";
    return name_ + ", " + std::to_string(bitrate_kbps_) + " kbps, " + compression + ", " + quality;
}

bool AudioFormat::is_lossless() const {
    return lossless_;
}

} // namespace audio_collection
