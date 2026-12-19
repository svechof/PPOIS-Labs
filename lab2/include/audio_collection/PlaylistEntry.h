#pragma once

namespace audio_collection {

class Track;

/// @brief Запись трека в плейлисте.
class PlaylistEntry {
public:
    /// @brief Создаёт запись плейлиста с проверкой позиции.
    /// @param track Трек.
    /// @param position Позиция.
    /// @throws InvalidPlaylistEntryException Если позиция меньше 1.
    PlaylistEntry(const Track& track, int position);

    /// @brief Перемещает запись на другую позицию.
    /// @param position Позиция.
    /// @return `true`, если позиция изменилась.
    /// @throws InvalidPlaylistEntryException Если позиция меньше 1.
    bool move_to(int position);

    /// @brief Проверяет, идёт ли запись раньше другой.
    /// @param other Другой объект того же класса.
    /// @return `true`, если позиция записи меньше.
    [[nodiscard]] bool is_before(const PlaylistEntry& other) const;

    /// @brief Проверяет, стоит ли запись на заданной позиции.
    /// @param position Позиция.
    /// @return `true`, если позиции совпадают.
    [[nodiscard]] bool is_at(int position) const;

    /// @brief Возвращает длительность трека записи в секундах.
    /// @return Число секунд.
    [[nodiscard]] int duration_seconds() const;

    /// @brief Переключает признак избранной записи.
    /// @return Новое значение признака.
    bool toggle_favorite();

    /// @brief Проверяет совпадение позиций записей.
    /// @param other Другой объект того же класса.
    /// @return `true`, если позиции равны.
    [[nodiscard]] bool shares_position_with(const PlaylistEntry& other) const;

private:
    const Track& track_;       ///< Трек записи.
    int position_;             ///< Позиция в плейлисте (с 1).
    bool is_favorite_ = false; ///< Признак избранной записи.
};

} // namespace audio_collection
