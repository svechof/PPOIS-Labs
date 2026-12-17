#pragma once

#include <stdexcept>
#include <string>

namespace audio_collection {

/// @brief Базовый класс исключений домена «Аудио коллекция».
class AudioCollectionException : public std::runtime_error {
public:
    /// @brief Создаёт исключение с заданным сообщением.
    /// @param message Текст сообщения, возвращаемый методом what().
    explicit AudioCollectionException(const std::string& message);
};

} // namespace audio_collection
