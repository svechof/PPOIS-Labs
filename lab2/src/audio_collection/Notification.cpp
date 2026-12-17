#include "audio_collection/Notification.h"

#include "audio_collection/detail/text_utils.h"

#include <string>
#include <string_view>
#include <utility>

namespace audio_collection {

Notification::Notification(std::string title, std::string_view message) : title_(std::move(title)), message_(message) {
}

bool Notification::mark_read() {
    if (is_read_) {
        return false;
    }
    is_read_ = true;
    return true;
}

bool Notification::is_important() const {
    const bool important_title = detail::contains_ignore_case(title_, "важно");
    const bool exclamation = message_.find('!') != std::string::npos;
    return important_title || exclamation;
}

std::string Notification::preview() const {
    return title_ + ": " + message_;
}

} // namespace audio_collection
