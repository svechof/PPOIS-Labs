#pragma once

#include <string>

namespace audio_collection {

class Genre;

/// @brief Поисковый запрос по трекам.
class SearchQuery {
public:
    /// @brief Создаёт поисковый запрос.
    /// @param text Текст.
    /// @param min_duration_seconds Минимальная длительность в секундах.
    /// @param genre_name Название жанра.
    SearchQuery(std::string text, int min_duration_seconds, std::string genre_name);

    /// @brief Проверяет, пуст ли запрос.
    /// @return `true`, если не задано ни одного условия.
    [[nodiscard]] bool is_empty() const;

    /// @brief Проверяет вхождение текста запроса в название без учёта регистра.
    /// @param title Название.
    /// @return `true`, если название подходит.
    [[nodiscard]] bool matches_title(const std::string& title) const;

    /// @brief Проверяет соответствие жанра трека запросу.
    /// @param genre Жанр.
    /// @return `true`, если жанр подходит.
    [[nodiscard]] bool matches_genre(const Genre& genre) const;

    /// @brief Проверяет, достаточна ли длительность трека.
    /// @param duration_seconds Длительность в секундах.
    /// @return `true`, если длительность не меньше минимальной.
    [[nodiscard]] bool accepts_duration(int duration_seconds) const;

private:
    std::string text_;         ///< Текстовая часть запроса.
    std::string genre_name_;   ///< Требуемый жанр (пустая строка — любой).
    int min_duration_seconds_; ///< Минимальная длительность трека в секундах.
};

} // namespace audio_collection
