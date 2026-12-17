#pragma once

#include <string>

namespace audio_collection {

/// @brief Пресет эквалайзера с усилением частот.
class EqualizerPreset {
public:
    /// @brief Создаёт пресет эквалайзера.
    /// @param bass_gain Усиление низких частот в дБ.
    /// @param name Имя.
    /// @param treble_gain Усиление высоких частот в дБ.
    EqualizerPreset(double bass_gain, std::string name, double treble_gain);

    /// @brief Проверяет, является ли пресет плоским.
    /// @return `true`, если оба усиления близки к нулю.
    [[nodiscard]] bool is_flat() const;

    /// @brief Усиливает низкие частоты с ограничением диапазона.
    /// @param delta Величина изменения.
    /// @return Новое усиление низких частот.
    double boost_bass(double delta);

    /// @brief Сравнивает название пресета без учёта регистра.
    /// @param name Имя.
    /// @return `true`, если названия совпадают.
    [[nodiscard]] bool matches_name(const std::string& name) const;

private:
    std::string name_;   ///< Название пресета.
    double bass_gain_;   ///< Усиление низких частот в дБ.
    double treble_gain_; ///< Усиление высоких частот в дБ.
};

} // namespace audio_collection
