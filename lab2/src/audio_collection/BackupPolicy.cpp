#include "audio_collection/BackupPolicy.h"

namespace audio_collection {
namespace {

constexpr int kCompressFileThreshold = 10;

} // namespace

BackupPolicy::BackupPolicy(int interval_days) : interval_days_(interval_days) {
}

bool BackupPolicy::is_due(int days_since_last_backup) const {
    return days_since_last_backup >= interval_days_;
}

bool BackupPolicy::can_keep_more(int existing_copies) const {
    return existing_copies < max_copies_;
}

bool BackupPolicy::should_compress(int file_count) const {
    return compress_ && file_count > kCompressFileThreshold;
}

void BackupPolicy::set_max_copies(int max_copies) {
    if (max_copies > 0) {
        max_copies_ = max_copies;
    }
}

void BackupPolicy::enable_compression() {
    compress_ = true;
}

} // namespace audio_collection
