#include "audio_collection/ShareLink.h"

#include "audio_collection/detail/text_utils.h"

#include <string>
#include <utility>

namespace audio_collection {

ShareLink::ShareLink(std::string url, int expires_in_days) : url_(std::move(url)), expires_in_days_(expires_in_days) {
}

bool ShareLink::is_expired(int days_since_creation) const {
    return days_since_creation >= expires_in_days_;
}

bool ShareLink::extend(int extra_days) {
    if (extra_days <= 0) {
        return false;
    }
    expires_in_days_ += extra_days;
    return true;
}

int ShareLink::open() {
    ++access_count_;
    return access_count_;
}

bool ShareLink::has_url(const std::string& url) const {
    return detail::equals_ignore_case(url_, url);
}

} // namespace audio_collection
