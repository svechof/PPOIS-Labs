#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

namespace audio_collection {

/// @brief Недопустимая позиция трека в плейлисте.
class InvalidPlaylistEntryException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    /// @param position Позиция в плейлисте.
    explicit InvalidPlaylistEntryException(int position);
};

} // namespace audio_collection
