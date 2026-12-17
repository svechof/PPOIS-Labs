#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

namespace audio_collection {

/// @brief В очереди воспроизведения нет следующего трека.
class TrackNotFoundException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    explicit TrackNotFoundException();
};

} // namespace audio_collection
