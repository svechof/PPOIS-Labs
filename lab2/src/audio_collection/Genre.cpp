#include "audio_collection/Genre.h"

#include "audio_collection/detail/text_utils.h"

#include <stdexcept>
#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr int kMinPopularity = 0;
constexpr int kMaxPopularity = 100;

} // namespace

Genre::Genre(std::string name, int popularity, std::string description)
    : name_(std::move(name)), description_(std::move(description)), popularity_(popularity) {
    if (popularity_ < kMinPopularity || popularity_ > kMaxPopularity) {
        throw std::invalid_argument("Популярность жанра должна быть в диапазоне 0..100");
    }
}

bool Genre::matches_name(const std::string& name) const {
    return detail::equals_ignore_case(name_, name);
}

std::string Genre::describe() const {
    return name_ + " — " + description_ + " (популярность " + std::to_string(popularity_) + "%)";
}

} // namespace audio_collection
