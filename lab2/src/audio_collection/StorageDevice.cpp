#include "audio_collection/StorageDevice.h"

#include "audio_collection/StorageFolder.h"
#include "audio_collection/detail/text_utils.h"

#include <string>
#include <utility>

namespace audio_collection {

StorageDevice::StorageDevice(std::string name, int capacity_mb) : name_(std::move(name)), capacity_mb_(capacity_mb) {
}

bool StorageDevice::add_folder(const StorageFolder& folder) {
    int planned_mb = folder.capacity_mb();
    for (const StorageFolder& existing : folders_) {
        planned_mb += existing.capacity_mb();
    }
    if (planned_mb > capacity_mb_) {
        return false;
    }
    folders_.push_back(folder);
    return true;
}

int StorageDevice::total_free_mb() const {
    int total_mb = 0;
    for (const StorageFolder& folder : folders_) {
        total_mb += folder.free_space_mb();
    }
    return total_mb;
}

bool StorageDevice::named(const std::string& name) const {
    return detail::equals_ignore_case(name_, name);
}

} // namespace audio_collection
