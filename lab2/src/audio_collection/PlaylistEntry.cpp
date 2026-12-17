#include "audio_collection/PlaylistEntry.h"

#include "audio_collection/Track.h"
#include "audio_collection/exceptions/InvalidPlaylistEntryException.h"

namespace audio_collection {
namespace {

constexpr int kMinPosition = 1;

} // namespace

PlaylistEntry::PlaylistEntry(const Track& track, int position) : track_(track), position_(position) {
    if (position < kMinPosition) {
        throw InvalidPlaylistEntryException(position);
    }
}

bool PlaylistEntry::move_to(int position) {
    if (position < kMinPosition) {
        throw InvalidPlaylistEntryException(position);
    }
    if (position == position_) {
        return false;
    }
    position_ = position;
    return true;
}

bool PlaylistEntry::is_before(const PlaylistEntry& other) const {
    return position_ < other.position_;
}

bool PlaylistEntry::is_at(int position) const {
    return position_ == position;
}

bool PlaylistEntry::shares_position_with(const PlaylistEntry& other) const {
    return position_ == other.position_;
}

int PlaylistEntry::duration_seconds() const {
    return track_.duration_seconds();
}

bool PlaylistEntry::toggle_favorite() {
    is_favorite_ = !is_favorite_;
    return is_favorite_;
}

} // namespace audio_collection
