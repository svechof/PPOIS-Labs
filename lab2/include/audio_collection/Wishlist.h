#pragma once

#include "audio_collection/WishlistItem.h"

#include <string>
#include <vector>

namespace audio_collection {

/// @brief Список желаемых покупок.
class Wishlist {
public:
    /// @brief Создаёт пустой список желаний.
    /// @param owner_name Имя владельца.
    /// @param created_year Год создания.
    Wishlist(std::string owner_name, int created_year);

    /// @brief Добавляет желание, если альбома ещё нет в списке.
    /// @param item Элемент списка желаний.
    /// @return `true`, если элемент добавлен.
    bool add_item(const WishlistItem& item);

    /// @brief Суммирует цены элементов списка.
    /// @return Общая стоимость.
    [[nodiscard]] int total_price() const;

    /// @brief Формирует описание списка желаний.
    /// @return Строка с владельцем, годом и числом элементов.
    [[nodiscard]] std::string wishlist_info() const;

private:
    std::string owner_name_;          ///< Имя владельца списка.
    std::vector<WishlistItem> items_; ///< Элементы списка желаний.
    int created_year_;                ///< Год создания списка.
};

} // namespace audio_collection
