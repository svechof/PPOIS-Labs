#include "audio_collection/Tag.h"

#include "audio_collection/detail/text_utils.h"

#include <string>
#include <string_view>
#include <utility>

namespace audio_collection {

Tag::Tag(std::string name, std::string_view description) : name_(std::move(name)), description_(description) {
}

bool Tag::recognizes(const std::string& name) {
    if (!detail::equals_ignore_case(name_, name)) {
        return false;
    }
    ++usage_count_;
    return true;
}

std::string Tag::summary() const {
    return name_ + " — " + description_ + " (использований: " + std::to_string(usage_count_) + ")";
}

} // namespace audio_collection
