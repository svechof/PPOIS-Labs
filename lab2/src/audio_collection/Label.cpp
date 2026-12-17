#include "audio_collection/Label.h"

#include <string>
#include <utility>

namespace audio_collection {

Label::Label(std::string name, int founded_year, std::string country)
    : name_(std::move(name)), country_(std::move(country)), founded_year_(founded_year) {
}

int Label::age(int current_year) const {
    if (current_year < founded_year_) {
        return 0;
    }
    return current_year - founded_year_;
}

std::string Label::display_title() const {
    return name_ + " (" + country_ + ")";
}

} // namespace audio_collection
