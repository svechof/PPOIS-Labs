#include "audio_collection/ImportJob.h"

#include "audio_collection/detail/text_utils.h"
#include "audio_collection/exceptions/ImportFailedException.h"

#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr int kPercentScale = 100;

} // namespace

ImportJob::ImportJob(std::string source_path) : source_path_(std::move(source_path)) {
}

void ImportJob::record_import(bool succeeded) {
    if (succeeded) {
        ++imported_count_;
    } else {
        ++failed_count_;
    }
}

int ImportJob::success_rate() const {
    const int total = imported_count_ + failed_count_;
    if (total == 0 || imported_count_ == 0) {
        throw ImportFailedException();
    }
    return (imported_count_ * kPercentScale) / total;
}

bool ImportJob::matches_source(const std::string& path) const {
    return detail::equals_ignore_case(source_path_, path);
}

} // namespace audio_collection
