#pragma once

#include "audio_collection/Album.h"

#include <cstddef>
#include <string>
#include <vector>

namespace audio_collection {

class SearchQuery;

/// @brief Библиотека альбомов пользователя.
class Library {
public:
    /// @brief Создаёт пустую библиотеку.
    /// @param name Имя.
    /// @param created_year Год создания.
    Library(std::string name, int created_year);

    /// @brief Добавляет альбом, если альбома с таким названием ещё нет.
    /// @param album Альбом.
    /// @return `true`, если альбом добавлен.
    bool add_album(const Album& album);

    /// @brief Считает треки во всех альбомах.
    /// @return Общее число треков.
    [[nodiscard]] int total_tracks() const;

    /// @brief Считает треки, подходящие под запрос.
    /// @param query Поисковый запрос.
    /// @return Число найденных треков.
    [[nodiscard]] std::size_t count_matching(const SearchQuery& query) const;

    /// @brief Возвращает число альбомов.
    /// @return Число альбомов.
    [[nodiscard]] std::size_t album_count() const;

    /// @brief Сравнивает название библиотеки без учёта регистра.
    /// @param name Имя.
    /// @return `true`, если названия совпадают.
    [[nodiscard]] bool library_named(const std::string& name) const;

    /// @brief Вычисляет возраст библиотеки.
    /// @param current_year Текущий год.
    /// @return Число лет с года создания или 0.
    [[nodiscard]] int age(int current_year) const;

private:
    std::string name_;          ///< Название библиотеки.
    std::vector<Album> albums_; ///< Альбомы библиотеки.
    int created_year_;          ///< Год создания библиотеки.
};

} // namespace audio_collection
