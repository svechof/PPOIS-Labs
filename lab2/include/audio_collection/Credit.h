#pragma once

#include <string>

namespace audio_collection {

/// @brief Участник создания трека с долей роялти.
class Credit {
public:
    /// @brief Создаёт участника записи.
    /// @param person_name Имя человека.
    /// @param royalty_percent Доля роялти в процентах.
    /// @param role Роль в создании трека.
    Credit(std::string person_name, int royalty_percent, std::string role);

    /// @brief Проверяет, является ли участник исполнителем.
    /// @return `true`, если роль — performer.
    [[nodiscard]] bool is_performer() const;

    /// @brief Вычисляет роялти с суммы.
    /// @param amount Сумма.
    /// @return Сумма роялти.
    [[nodiscard]] double royalty_for(double amount) const;

    /// @brief Формирует строку титров участника.
    /// @return Строка с именем и ролью.
    [[nodiscard]] std::string credit_line() const;

private:
    std::string person_name_; ///< Имя участника.
    std::string role_;        ///< Роль участника.
    int royalty_percent_;     ///< Доля роялти в процентах.
};

} // namespace audio_collection
