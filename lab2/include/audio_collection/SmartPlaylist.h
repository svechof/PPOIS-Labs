#pragma once

#include <string>

namespace audio_collection {

/// @brief Умный плейлист с правилом отбора треков.
class SmartPlaylist {
public:
    /// @brief Создаёт правило умного плейлиста.
    /// @param name Имя.
    /// @param min_stars Минимальное число звёзд.
    /// @param genre_name Название жанра.
    SmartPlaylist(std::string name, int min_stars, std::string genre_name);

    /// @brief Проверяет, подходит ли трек под правило.
    /// @param stars Оценка в звёздах (1–5).
    /// @param genre_name Название жанра.
    /// @return `true`, если оценка и жанр удовлетворяют правилу.
    [[nodiscard]] bool accepts(int stars, const std::string& genre_name) const;

    /// @brief Формирует текстовое описание правила.
    /// @return Строка с названием, порогом и жанром.
    [[nodiscard]] std::string describe_rule() const;

private:
    std::string name_;       ///< Название умного плейлиста.
    int min_stars_;          ///< Минимальное число звёзд.
    std::string genre_name_; ///< Требуемый жанр (пустая строка — любой).
};

} // namespace audio_collection
