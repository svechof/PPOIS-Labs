#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

namespace audio_collection {

/// @brief Недопустимая позиция закладки.
class InvalidBookmarkException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    /// @param position_seconds Позиция в секундах.
    explicit InvalidBookmarkException(int position_seconds);
};

} // namespace audio_collection
