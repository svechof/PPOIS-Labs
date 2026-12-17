#pragma once

#include "audio_collection/PlaylistEntry.h"

#include <string>
#include <vector>

namespace audio_collection {

/// @brief Пользовательский плейлист.
class Playlist {
public:
    /// @brief Создаёт пустой плейлист.
    /// @param name Имя.
    /// @param created_year Год создания.
    Playlist(std::string name, int created_year);

    /// @brief Добавляет запись, если позиция ещё не занята.
    /// @param entry Запись плейлиста.
    /// @return `true`, если запись добавлена.
    bool add_entry(const PlaylistEntry& entry);

    /// @brief Суммирует длительности записей плейлиста.
    /// @return Общая длительность в секундах.
    [[nodiscard]] int total_seconds() const;

    /// @brief Формирует описание плейлиста.
    /// @return Строка с названием, годом и числом записей.
    [[nodiscard]] std::string playlist_info() const;

private:
    std::string name_;                   ///< Название плейлиста.
    std::vector<PlaylistEntry> entries_; ///< Записи плейлиста.
    int created_year_;                   ///< Год создания плейлиста.
};

} // namespace audio_collection
