#include "audio_collection/Player.h"

#include "audio_collection/EqualizerPreset.h"
#include "audio_collection/Track.h"
#include "audio_collection/exceptions/InvalidVolumeException.h"

namespace audio_collection {
namespace {

constexpr int kMinVolume = 0;
constexpr int kMaxVolume = 100;

} // namespace

Player::Player(int volume) : volume_(volume), queue_(false) {
    if (volume < kMinVolume || volume > kMaxVolume) {
        throw InvalidVolumeException(volume);
    }
}

void Player::add_to_queue(const Track& track) {
    queue_.enqueue(track);
}

const Track& Player::start_playback() {
    return queue_.next();
}

bool Player::skip_to_next() {
    if (!queue_.has_next()) {
        return false;
    }
    queue_.next();
    return true;
}

bool Player::set_volume(int volume) {
    if (volume < kMinVolume || volume > kMaxVolume) {
        throw InvalidVolumeException(volume);
    }
    if (volume == volume_) {
        return false;
    }
    volume_ = volume;
    return true;
}

void Player::enable_equalizer(const EqualizerPreset& preset) {
    equalizer_.apply_preset(preset);
}

void Player::disable_equalizer() {
    equalizer_.reset();
}

} // namespace audio_collection
