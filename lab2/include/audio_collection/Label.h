#pragma once

#include <string>

namespace audio_collection {

/// @brief Звукозаписывающий лейбл.
class Label {
public:
    /// @brief Создаёт лейбл.
    /// @param name Имя.
    /// @param founded_year Год основания.
    /// @param country Страна.
    Label(std::string name, int founded_year, std::string country);

    /// @brief Вычисляет возраст лейбла.
    /// @param current_year Текущий год.
    /// @return Число лет с года основания или 0.
    [[nodiscard]] int age(int current_year) const;

    /// @brief Формирует заголовок лейбла.
    /// @return Строка с названием и страной.
    [[nodiscard]] std::string display_title() const;

private:
    std::string name_;    ///< Название лейбла.
    std::string country_; ///< Страна регистрации.
    int founded_year_;    ///< Год основания.
};

} // namespace audio_collection
