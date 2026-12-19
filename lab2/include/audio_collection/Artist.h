#pragma once

#include <string>

namespace audio_collection {

/// @brief Исполнитель (артист) аудиоколлекции.
class Artist {
public:
    /// @brief Создаёт исполнителя.
    /// @param name Имя.
    /// @param debut_year Год дебюта.
    /// @param country Страна.
    Artist(std::string name, int debut_year, std::string country);

    /// @brief Вычисляет стаж исполнителя.
    /// @param current_year Текущий год.
    /// @return Стаж в годах или 0 для будущего дебюта.
    [[nodiscard]] int career_years(int current_year) const;

    /// @brief Проверяет страну исполнителя.
    /// @param country Страна.
    /// @return `true`, если страны совпадают без учёта регистра.
    [[nodiscard]] bool is_from_country(const std::string& country) const;

    /// @brief Формирует краткий профиль исполнителя.
    /// @param current_year Текущий год.
    /// @return Строка с именем, страной и стажем.
    [[nodiscard]] std::string profile(int current_year) const;

private:
    std::string name_;    ///< Имя исполнителя.
    std::string country_; ///< Страна исполнителя.
    int debut_year_;      ///< Год дебюта.
};

} // namespace audio_collection
