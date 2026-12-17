#include "audio_collection/ExportJob.h"

#include "audio_collection/detail/text_utils.h"

#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr int kPercentScale = 100;

} // namespace

ExportJob::ExportJob(std::string target_path, int total_count)
    : target_path_(std::move(target_path)), total_count_(total_count) {
}

bool ExportJob::export_more(int count) {
    if (count <= 0 || (exported_count_ + count) > total_count_) {
        return false;
    }
    exported_count_ += count;
    return true;
}

int ExportJob::progress_percent() const {
    if (total_count_ <= 0) {
        return 0;
    }
    return (exported_count_ * kPercentScale) / total_count_;
}

bool ExportJob::targets(const std::string& path) const {
    return detail::equals_ignore_case(target_path_, path);
}

} // namespace audio_collection
