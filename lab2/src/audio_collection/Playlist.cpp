#include "audio_collection/Playlist.h"

#include "audio_collection/PlaylistEntry.h"

#include <string>
#include <utility>

namespace audio_collection {

Playlist::Playlist(std::string name, int created_year) : name_(std::move(name)), created_year_(created_year) {
}

bool Playlist::add_entry(const PlaylistEntry& entry) {
    for (const PlaylistEntry& existing : entries_) {
        if (existing.shares_position_with(entry)) {
            return false;
        }
    }
    entries_.push_back(entry);
    return true;
}

int Playlist::total_seconds() const {
    int total = 0;
    for (const PlaylistEntry& entry : entries_) {
        total += entry.duration_seconds();
    }
    return total;
}

std::string Playlist::playlist_info() const {
    const std::string count = std::to_string(entries_.size());
    return name_ + " (" + std::to_string(created_year_) + "), записей: " + count;
}

} // namespace audio_collection
