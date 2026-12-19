#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

namespace audio_collection {

/// @brief Импорт не удался: не импортировано ни одного файла.
class ImportFailedException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    explicit ImportFailedException();
};

} // namespace audio_collection
