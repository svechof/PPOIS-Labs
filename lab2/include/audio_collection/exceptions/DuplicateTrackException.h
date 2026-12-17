#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

namespace audio_collection {

/// @brief Трек уже добавлен в альбом.
class DuplicateTrackException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    explicit DuplicateTrackException();
};

} // namespace audio_collection
