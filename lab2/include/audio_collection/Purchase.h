#pragma once

namespace audio_collection {

class Album;
class Store;

/// @brief Покупка альбома в магазине.
class Purchase {
public:
    /// @brief Создаёт покупку с проверкой цены.
    /// @param store Магазин.
    /// @param album Альбом.
    /// @param price_paid Уплаченная цена.
    /// @throws PurchaseFailedException Если указана отрицательная цена.
    Purchase(const Store& store, const Album& album, int price_paid);

    /// @brief Проверяет, является ли покупка дорогой.
    /// @return `true`, если цена выше 1500.
    [[nodiscard]] bool is_expensive() const;

    /// @brief Проверяет, совершена ли покупка в указанном магазине и для указанного альбома.
    /// @param store Магазин.
    /// @param album Альбом.
    /// @return `true`, если магазин и альбом совпадают.
    [[nodiscard]] bool is_purchase_of(const Store& store, const Album& album) const;

    /// @brief Вычисляет сумму возврата.
    /// @param percent Процент.
    /// @return Сумма возврата или 0 при некорректном проценте.
    [[nodiscard]] int refund_amount(int percent) const;

private:
    const Store& store_; ///< Магазин покупки.
    const Album& album_; ///< Купленный альбом.
    int price_paid_;     ///< Уплаченная цена.
};

} // namespace audio_collection
