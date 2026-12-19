#include "audio_collection/AppSettings.h"

#include "audio_collection/detail/text_utils.h"
#include "audio_collection/exceptions/InvalidVolumeException.h"

#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr int kMinVolume = 0;
constexpr int kMaxVolume = 100;
constexpr int kDefaultVolume = 70;
constexpr const char* kDefaultLanguage = "ru";
constexpr const char* kDefaultTheme = "light";

bool is_supported_language(const std::string& language) {
    return detail::equals_ignore_case(language, "ru") || detail::equals_ignore_case(language, "en");
}

} // namespace

AppSettings::AppSettings(std::string language, int default_volume, std::string theme)
    : language_(std::move(language)), theme_(std::move(theme)), default_volume_(default_volume) {
    if (default_volume < kMinVolume || default_volume > kMaxVolume) {
        throw InvalidVolumeException(default_volume);
    }
}

bool AppSettings::change_language(const std::string& language) {
    if (!is_supported_language(language) || detail::equals_ignore_case(language_, language)) {
        return false;
    }
    language_ = language;
    return true;
}

bool AppSettings::reset_to_defaults() {
    const bool unchanged = detail::equals_ignore_case(language_, kDefaultLanguage) &&
                           detail::equals_ignore_case(theme_, kDefaultTheme) && default_volume_ == kDefaultVolume;
    if (unchanged) {
        return false;
    }
    language_ = kDefaultLanguage;
    theme_ = kDefaultTheme;
    default_volume_ = kDefaultVolume;
    return true;
}

bool AppSettings::set_default_volume(int volume) {
    if (volume < kMinVolume || volume > kMaxVolume) {
        throw InvalidVolumeException(volume);
    }
    if (volume == default_volume_) {
        return false;
    }
    default_volume_ = volume;
    return true;
}

bool AppSettings::uses_theme(const std::string& theme) const {
    return detail::equals_ignore_case(theme_, theme);
}

} // namespace audio_collection
