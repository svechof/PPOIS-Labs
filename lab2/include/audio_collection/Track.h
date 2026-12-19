#pragma once

#include "audio_collection/AudioFormat.h"
#include "audio_collection/Duration.h"
#include "audio_collection/Genre.h"

#include <string>

namespace audio_collection {

class SearchQuery;

/// @brief Аудиотрек с длительностью, форматом и жанром.
class Track {
public:
    /// @brief Создаёт трек.
    /// @param title Название.
    /// @param duration Длительность.
    /// @param format Аудиоформат.
    /// @param genre Жанр.
    Track(std::string title, Duration duration, AudioFormat format, Genre genre);

    /// @brief Сравнивает длительность трека с другой длительностью.
    /// @param other Другой объект того же класса.
    /// @return `true`, если трек длится дольше.
    [[nodiscard]] bool is_longer_than(const Duration& other) const;

    /// @brief Оценивает размер трека в килобайтах.
    /// @return Размер файла в килобайтах.
    [[nodiscard]] int estimated_size_kb() const;

    /// @brief Возвращает длительность трека в секундах.
    /// @return Число секунд.
    [[nodiscard]] int duration_seconds() const;

    /// @brief Переименовывает трек.
    /// @param title Название.
    /// @return `true`, если название изменилось.
    bool rename(const std::string& title);

    /// @brief Меняет жанр трека.
    /// @param genre Жанр.
    /// @return `true`, если описание жанра изменилось.
    bool change_genre(const Genre& genre);

    /// @brief Проверяет соответствие трека поисковому запросу.
    /// @param query Поисковый запрос.
    /// @return `true`, если трек подходит под запрос.
    [[nodiscard]] bool matches_query(const SearchQuery& query) const;

private:
    std::string title_;  ///< Название трека.
    Duration duration_;  ///< Длительность трека.
    AudioFormat format_; ///< Формат и битрейт трека.
    Genre genre_;        ///< Жанр трека.
};

} // namespace audio_collection
