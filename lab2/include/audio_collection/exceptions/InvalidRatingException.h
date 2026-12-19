#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

namespace audio_collection {

/// @brief Оценка вне допустимого диапазона 1–5.
class InvalidRatingException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    /// @param stars Число звёзд.
    explicit InvalidRatingException(int stars);
};

} // namespace audio_collection
