#include "audio_collection/StorageFolder.h"

#include "audio_collection/AudioFile.h"
#include "audio_collection/detail/text_utils.h"

#include <string>
#include <utility>

namespace audio_collection {

StorageFolder::StorageFolder(std::string path, int capacity_mb) : path_(std::move(path)), capacity_mb_(capacity_mb) {
}

int StorageFolder::capacity_mb() const {
    return capacity_mb_;
}

int StorageFolder::free_space_mb() const {
    const int free_mb = capacity_mb_ - used_mb_;
    return free_mb > 0 ? free_mb : 0;
}

bool StorageFolder::can_store(const AudioFile& file) const {
    return file.fits_into(free_space_mb());
}

bool StorageFolder::reserve(int megabytes) {
    if (megabytes <= 0 || megabytes > free_space_mb()) {
        return false;
    }
    used_mb_ += megabytes;
    return true;
}

bool StorageFolder::matches_path(const std::string& path) const {
    return detail::equals_ignore_case(path_, path);
}

} // namespace audio_collection
