#pragma once

namespace audio_collection {

class Duration;

/// @brief Сеанс прослушивания музыки.
class PlaybackSession {
public:
    /// @brief Создаёт сеанс прослушивания.
    /// @param started_at_minute Минута начала сессии.
    explicit PlaybackSession(int started_at_minute);

    /// @brief Учитывает проигранный трек.
    /// @param duration Длительность.
    void record_play(const Duration& duration);

    /// @brief Вычисляет среднюю длительность трека в сеансе.
    /// @return Средняя длительность в секундах.
    [[nodiscard]] double average_track_seconds() const;

    /// @brief Проверяет, начался ли сеанс вечером.
    /// @return `true`, если сеанс начался не раньше 18:00.
    [[nodiscard]] bool starts_in_evening() const;

private:
    int started_at_minute_; ///< Минута суток начала сеанса.
    int tracks_played_ = 0; ///< Число проигранных треков.
    int total_seconds_ = 0; ///< Суммарная длительность прослушивания.
};

} // namespace audio_collection
