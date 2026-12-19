#pragma once

namespace audio_collection {

/// @brief Максимум результатов по умолчанию.
inline constexpr int kDefaultMaxResults = 5;

/// @brief Движок отбора рекомендаций.
class RecommendationEngine {
public:
    /// @brief Создаёт движок рекомендаций.
    /// @param min_score Минимальная оценка.
    explicit RecommendationEngine(double min_score);

    /// @brief Проверяет, проходит ли рекомендация порог.
    /// @param score Оценка от 0 до 1.
    /// @return `true`, если оценка не ниже порога.
    [[nodiscard]] bool passes(double score) const;

    /// @brief Ограничивает число результатов.
    /// @param requested Запрошенное количество.
    /// @return Число результатов не больше максимума.
    [[nodiscard]] int limit_results(int requested) const;

    /// @brief Задаёт максимум результатов, если значение положительно.
    /// @param max_results Максимум результатов.
    void set_max_results(int max_results);

    /// @brief Включает учёт истории прослушиваний.
    void enable_history();

    /// @brief Проверяет, учитывается ли история прослушиваний.
    /// @return `true`, если история учитывается.
    [[nodiscard]] bool history_enabled() const;

private:
    double min_score_;                     ///< Минимальная оценка для отбора.
    int max_results_ = kDefaultMaxResults; ///< Максимальное число результатов.
    bool uses_history_ = false;            ///< Признак учёта истории прослушиваний.
};

} // namespace audio_collection
