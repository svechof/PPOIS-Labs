#include "audio_collection/AudioFile.h"

#include "audio_collection/AudioFormat.h"
#include "audio_collection/Track.h"
#include "audio_collection/detail/text_utils.h"

#include <stdexcept>
#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr long long kBytesPerMegabyte = 1024LL * 1024LL;

} // namespace

AudioFile::AudioFile(std::string path, long long size_bytes, const Track& track, AudioFormat format)
    : path_(std::move(path)), size_bytes_(size_bytes), track_(track), format_(std::move(format)) {
    if (size_bytes_ < 0) {
        throw std::invalid_argument("Размер файла не может быть отрицательным");
    }
}

int AudioFile::size_mb() const {
    return static_cast<int>((size_bytes_ + kBytesPerMegabyte - 1) / kBytesPerMegabyte);
}

bool AudioFile::is_larger_than(const AudioFile& other) const {
    return size_bytes_ > other.size_bytes_;
}

bool AudioFile::is_lossless() const {
    return format_.is_lossless();
}

bool AudioFile::fits_into(int capacity_mb) const {
    if (capacity_mb <= 0) {
        return size_bytes_ <= 0;
    }
    const long long limit = static_cast<long long>(capacity_mb) * kBytesPerMegabyte;
    return size_bytes_ <= limit;
}

bool AudioFile::has_extension(const std::string& extension) const {
    return detail::ends_with_ignore_case(path_, extension);
}

bool AudioFile::belongs_to(const Track& track) const {
    return &track_ == &track;
}

} // namespace audio_collection
