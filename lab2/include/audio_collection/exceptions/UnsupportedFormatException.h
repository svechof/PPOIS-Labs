#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

#include <string>

namespace audio_collection {

/// @brief Аудиоформат не поддерживается конвертером.
class UnsupportedFormatException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    /// @param format_name Имя формата.
    explicit UnsupportedFormatException(const std::string& format_name);
};

} // namespace audio_collection
