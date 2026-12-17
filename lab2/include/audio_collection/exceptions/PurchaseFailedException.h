#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

namespace audio_collection {

/// @brief Покупка не выполнена из-за некорректной цены.
class PurchaseFailedException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    /// @param price Указанная цена.
    explicit PurchaseFailedException(int price);
};

} // namespace audio_collection
