#pragma once

#include <string>

namespace audio_collection {

/// @brief Подписка на музыкальный сервис.
class Subscription {
public:
    /// @brief Создаёт подписку.
    /// @param monthly_price Месячная цена.
    /// @param plan_name Название тарифа.
    /// @param paid_months Число оплаченных месяцев.
    Subscription(int monthly_price, std::string plan_name, int paid_months);

    /// @brief Вычисляет суммарную стоимость подписки.
    /// @return Всего оплачено.
    /// @throws SubscriptionExpiredException Если нет оплаченных месяцев.
    [[nodiscard]] int total_paid() const;

    /// @brief Продлевает подписку на заданное число месяцев.
    /// @param months Число месяцев.
    /// @return `true`, если подписка продлена.
    bool renew(int months);

    /// @brief Проверяет название тарифа без учёта регистра.
    /// @param plan_name Название тарифа.
    /// @return `true`, если тарифы совпадают.
    [[nodiscard]] bool is_plan(const std::string& plan_name) const;

private:
    std::string plan_name_; ///< Название тарифа.
    int monthly_price_;     ///< Месячная цена.
    int paid_months_;       ///< Число оплаченных месяцев.
};

} // namespace audio_collection
