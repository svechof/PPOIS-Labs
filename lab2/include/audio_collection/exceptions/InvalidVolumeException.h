#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

namespace audio_collection {

/// @brief Громкость вне допустимого диапазона 0–100.
class InvalidVolumeException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    /// @param volume Значение громкости.
    explicit InvalidVolumeException(int volume);
};

} // namespace audio_collection
