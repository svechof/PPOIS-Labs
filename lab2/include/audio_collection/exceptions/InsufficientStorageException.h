#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

namespace audio_collection {

/// @brief Недостаточно свободного места на устройстве хранения.
class InsufficientStorageException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    explicit InsufficientStorageException();
};

} // namespace audio_collection
