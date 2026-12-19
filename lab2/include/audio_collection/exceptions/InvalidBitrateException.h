#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

namespace audio_collection {

/// @brief Недопустимая скорость потока аудиоформата.
class InvalidBitrateException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    /// @param bitrate_kbps Битрейт в кбит/с.
    explicit InvalidBitrateException(int bitrate_kbps);
};

} // namespace audio_collection
