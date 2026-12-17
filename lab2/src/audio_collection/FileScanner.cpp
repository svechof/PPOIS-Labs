#include "audio_collection/FileScanner.h"

#include "audio_collection/detail/text_utils.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

namespace audio_collection {
namespace {

constexpr char kPathSeparator = '/';

} // namespace

FileScanner::FileScanner(std::string root_path, std::vector<std::string> supported_extensions)
    : root_path_(std::move(root_path)), supported_extensions_(std::move(supported_extensions)) {
}

bool FileScanner::register_file(const std::string& path) {
    if (!is_supported(path) || !is_in_root(path)) {
        return false;
    }
    ++scanned_count_;
    return true;
}

bool FileScanner::is_supported(const std::string& path) const {
    return std::any_of(
        supported_extensions_.begin(), supported_extensions_.end(),
        [&path](const std::string& extension) { return detail::ends_with_ignore_case(path, extension); });
}

bool FileScanner::is_in_root(const std::string& path) const {
    if (!detail::starts_with_ignore_case(path, root_path_)) {
        return false;
    }
    if (path.size() == root_path_.size() || root_path_.empty()) {
        return true;
    }
    const bool root_ends_with_separator = root_path_.back() == kPathSeparator;
    return root_ends_with_separator || path[root_path_.size()] == kPathSeparator;
}

} // namespace audio_collection
