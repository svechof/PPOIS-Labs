#include "audio_collection/Collector.h"

#include "audio_collection/Library.h"

#include <cstddef>
#include <string>
#include <utility>

namespace audio_collection {
namespace {

bool is_valid_email(const std::string& email) {
    const std::size_t at_position = email.find('@');
    if (at_position == std::string::npos) {
        return false;
    }
    return at_position > 0 && (at_position + 1) < email.size();
}

} // namespace

Collector::Collector(std::string name, const Library& library, std::string email)
    : name_(std::move(name)), email_(std::move(email)), library_(library) {
}

bool Collector::change_email(const std::string& email) {
    if (!is_valid_email(email) || email == email_) {
        return false;
    }
    email_ = email;
    return true;
}

std::size_t Collector::count_albums() const {
    return library_.album_count();
}

std::string Collector::contact_line() const {
    return name_ + " <" + email_ + ">";
}

} // namespace audio_collection
