#pragma once

namespace audio_collection {

class Duration;

/// @brief История прослушиваний с ограничением размера.
class PlayHistory {
public:
    /// @brief Создаёт историю с ограничением на число записей.
    /// @param max_entries Максимум записей в истории.
    explicit PlayHistory(int max_entries);

    /// @brief Добавляет прослушивание, если история не заполнена.
    /// @param duration Длительность.
    /// @return `true`, если запись добавлена.
    bool add_play(const Duration& duration);

    /// @brief Проверяет, заполнена ли история.
    /// @return `true`, если достигнут предел записей.
    [[nodiscard]] bool is_full() const;

    /// @brief Вычисляет среднюю длительность прослушивания.
    /// @return Средняя длительность в секундах.
    [[nodiscard]] double average_play_seconds() const;

private:
    int max_entries_;       ///< Максимальное число записей.
    int play_count_ = 0;    ///< Число записей в истории.
    int total_seconds_ = 0; ///< Суммарная длительность прослушивания.
};

} // namespace audio_collection
