#pragma once

#include <string>

namespace audio_collection {

/// @brief Рекомендация альбома или трека.
class Recommendation {
public:
    /// @brief Создаёт рекомендацию.
    /// @param title Название.
    /// @param score Оценка от 0 до 1.
    /// @param reason Причина рекомендации.
    Recommendation(std::string title, double score, std::string reason);

    /// @brief Проверяет силу рекомендации.
    /// @return `true`, если оценка не ниже 0.7.
    [[nodiscard]] bool is_strong() const;

    /// @brief Повышает оценку рекомендации с ограничением до 1.
    /// @param delta Величина изменения.
    /// @return `true`, если оценка изменилась.
    bool raise_score(double delta);

    /// @brief Формирует пояснение рекомендации.
    /// @return Строка с названием и причиной.
    [[nodiscard]] std::string explanation() const;

private:
    std::string title_;  ///< Название рекомендуемого объекта.
    std::string reason_; ///< Причина рекомендации.
    double score_;       ///< Оценка рекомендации от 0 до 1.
};

} // namespace audio_collection
