#pragma once

#include "audio_collection/SearchQuery.h"

#include <cstddef>

namespace audio_collection {

class Library;
class Track;

/// @brief Поисковый движок по библиотеке.
class SearchEngine {
public:
    /// @brief Создаёт поисковый движок для библиотеки.
    /// @param library Библиотека.
    explicit SearchEngine(const Library& library);

    /// @brief Выполняет поиск по библиотеке и запоминает запрос.
    /// @param query Поисковый запрос.
    /// @return Число найденных треков.
    std::size_t search(const SearchQuery& query);

    /// @brief Проверяет трек по последнему запросу.
    /// @param track Трек.
    /// @return `true`, если трек подходит под последний запрос.
    [[nodiscard]] bool last_query_matches(const Track& track) const;

    /// @brief Возвращает число выполненных поисков.
    /// @return Счётчик поисков.
    [[nodiscard]] int searches_done() const;

private:
    const Library& library_; ///< Библиотека, в которой выполняется поиск.
    SearchQuery last_query_; ///< Последний выполненный запрос.
    int search_count_ = 0;   ///< Число выполненных поисков.
};

} // namespace audio_collection
