#pragma once

#include "audio_collection/EqualizerPreset.h"

namespace audio_collection {

/// @brief Эквалайзер плеера.
class Equalizer {
public:
    /// @brief Создаёт выключенный эквалайзер с плоским пресетом.
    Equalizer();

    /// @brief Применяет пресет и включает эквалайзер.
    /// @param preset Пресет эквалайзера.
    void apply_preset(const EqualizerPreset& preset);

    /// @brief Сбрасывает пресет на плоский и выключает эквалайзер.
    void reset();

private:
    EqualizerPreset preset_; ///< Текущий пресет эквалайзера.
    bool enabled_ = false;   ///< Признак включённого эквалайзера.
};

} // namespace audio_collection
