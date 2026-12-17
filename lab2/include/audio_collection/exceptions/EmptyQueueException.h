#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

namespace audio_collection {

/// @brief Очередь воспроизведения пуста.
class EmptyQueueException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    explicit EmptyQueueException();
};

} // namespace audio_collection
