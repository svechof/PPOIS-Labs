#pragma once

namespace audio_collection {

/// @brief Длительность аудиозаписи.
class Duration {
public:
    /// @brief Создаёт длительность с проверкой диапазонов.
    /// @param minutes Количество минут.
    /// @param seconds Количество секунд.
    /// @throws InvalidDurationException Если минуты отрицательны или секунды вне диапазона 0–59.
    Duration(int minutes, int seconds);

    /// @brief Переводит длительность в секунды.
    /// @return Общее число секунд.
    [[nodiscard]] int total_seconds() const;

    /// @brief Складывает две длительности.
    /// @param other Другой объект того же класса.
    /// @return Нормализованная сумма длительностей.
    [[nodiscard]] Duration plus(const Duration& other) const;

private:
    int minutes_; ///< Минуты.
    int seconds_; ///< Секунды (0–59).
};

} // namespace audio_collection
