#pragma once

#include "audio_collection/Artist.h"

#include <cstddef>
#include <string>
#include <vector>

namespace audio_collection {

class SearchQuery;
class Track;

/// @brief Музыкальный альбом исполнителя.
class Album {
public:
    /// @brief Создаёт альбом с пустым списком треков.
    /// @param title Название.
    /// @param release_year Год выпуска.
    /// @param artist Исполнитель.
    Album(std::string title, int release_year, Artist artist);

    /// @brief Добавляет трек в альбом.
    /// @param track Трек.
    /// @throws DuplicateTrackException Если трек уже есть в альбоме.
    void add_track(const Track& track);

    /// @brief Суммирует длительности всех треков.
    /// @return Общая длительность в секундах.
    [[nodiscard]] int total_duration() const;

    /// @brief Считает треки альбома.
    /// @return Число треков.
    [[nodiscard]] std::size_t track_count() const;

    /// @brief Считает треки, подходящие под запрос.
    /// @param query Поисковый запрос.
    /// @return Число подходящих треков.
    [[nodiscard]] std::size_t count_matching(const SearchQuery& query) const;

    /// @brief Проверяет название альбома без учёта регистра.
    /// @param title Название.
    /// @return `true`, если название совпадает.
    [[nodiscard]] bool matches_title(const std::string& title) const;

    /// @brief Проверяет совпадение названий двух альбомов.
    /// @param other Другой объект того же класса.
    /// @return `true`, если названия равны.
    [[nodiscard]] bool same_title_as(const Album& other) const;

    /// @brief Формирует описание альбома.
    /// @param current_year Текущий год.
    /// @return Строка с названием, годом и стажем исполнителя.
    [[nodiscard]] std::string album_info(int current_year) const;

private:
    std::string title_;                ///< Название альбома.
    int release_year_;                 ///< Год выпуска.
    Artist artist_;                    ///< Исполнитель альбома.
    std::vector<const Track*> tracks_; ///< Указатели на треки альбома.
};

} // namespace audio_collection
