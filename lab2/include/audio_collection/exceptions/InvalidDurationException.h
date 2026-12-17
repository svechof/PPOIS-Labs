#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

namespace audio_collection {

/// @brief Недопустимая длительность трека.
class InvalidDurationException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    /// @param minutes Минуты.
    /// @param seconds Секунды.
    explicit InvalidDurationException(int minutes, int seconds);
};

} // namespace audio_collection
