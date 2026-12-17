#include "audio_collection/Artist.h"

#include "audio_collection/detail/text_utils.h"

#include <string>
#include <utility>

namespace audio_collection {

Artist::Artist(std::string name, int debut_year, std::string country)
    : name_(std::move(name)), country_(std::move(country)), debut_year_(debut_year) {
}

int Artist::career_years(int current_year) const {
    if (current_year < debut_year_) {
        return 0;
    }
    return current_year - debut_year_;
}

bool Artist::is_from_country(const std::string& country) const {
    return detail::equals_ignore_case(country_, country);
}

std::string Artist::profile(int current_year) const {
    const std::string years = std::to_string(career_years(current_year));
    return name_ + " (" + country_ + "), в музыке " + years + " лет";
}

} // namespace audio_collection
