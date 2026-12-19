#include "audio_collection/Backup.h"

#include "audio_collection/AudioFile.h"
#include "audio_collection/StorageDevice.h"
#include "audio_collection/detail/text_utils.h"
#include "audio_collection/exceptions/InsufficientStorageException.h"

#include <string>
#include <utility>

namespace audio_collection {

Backup::Backup(std::string name, const StorageDevice& device) : name_(std::move(name)), device_(device) {
}

bool Backup::register_file(const AudioFile& file) {
    const int free_mb = device_.total_free_mb() - used_mb_;
    if (!file.fits_into(free_mb)) {
        throw InsufficientStorageException();
    }
    used_mb_ += file.size_mb();
    ++file_count_;
    return true;
}

bool Backup::is_empty() const {
    return file_count_ == 0;
}

bool Backup::named(const std::string& name) const {
    return detail::equals_ignore_case(name_, name);
}

} // namespace audio_collection
