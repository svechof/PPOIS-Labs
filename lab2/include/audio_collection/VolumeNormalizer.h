#pragma once

namespace audio_collection {

/// @brief Нормализатор громкости треков.
class VolumeNormalizer {
public:
    /// @brief Создаёт нормализатор с целевым уровнем.
    /// @param target_level Целевой уровень сигнала от 0 до 1.
    explicit VolumeNormalizer(double target_level);

    /// @brief Проверяет, превышает ли пик целевой уровень.
    /// @param peak_level Пиковый уровень сигнала от 0 до 1.
    /// @return `true`, если требуется нормализация.
    [[nodiscard]] bool needs_normalization(double peak_level) const;

    /// @brief Вычисляет усиление для приведения пика к целевому уровню.
    /// @param peak_level Пиковый уровень сигнала от 0 до 1.
    /// @return Усиление в дБ (0, если не требуется).
    double gain_for(double peak_level);

    /// @brief Возвращает число обработанных треков.
    /// @return Число обработанных треков.
    [[nodiscard]] int processed_files() const;

private:
    double target_level_;     ///< Целевой уровень сигнала от 0 до 1.
    int processed_count_ = 0; ///< Число обработанных треков.
};

} // namespace audio_collection
