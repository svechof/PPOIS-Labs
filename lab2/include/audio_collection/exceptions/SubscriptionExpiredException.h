#pragma once

#include "audio_collection/exceptions/AudioCollectionException.h"

namespace audio_collection {

/// @brief Подписка не оплачена ни за один месяц.
class SubscriptionExpiredException : public AudioCollectionException {
public:
    /// @brief Создаёт исключение с описанием ошибки.
    explicit SubscriptionExpiredException();
};

} // namespace audio_collection
