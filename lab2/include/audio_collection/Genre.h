#pragma once

#include <string>

namespace audio_collection {

/// @brief Музыкальный жанр.
class Genre {
public:
    /// @brief Создаёт жанр.
    /// @param name Имя.
    /// @param popularity Популярность в процентах (0–100).
    /// @param description Описание.
    Genre(std::string name, int popularity, std::string description);

    /// @brief Сравнивает название жанра без учёта регистра.
    /// @param name Имя.
    /// @return `true`, если названия совпадают.
    [[nodiscard]] bool matches_name(const std::string& name) const;

    /// @brief Формирует описание жанра.
    /// @return Строка с названием, описанием и популярностью.
    [[nodiscard]] std::string describe() const;

private:
    std::string name_;        ///< Название жанра.
    std::string description_; ///< Описание жанра.
    int popularity_;          ///< Популярность в процентах (0–100).
};

} // namespace audio_collection
