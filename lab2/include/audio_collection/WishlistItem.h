#pragma once

#include <string>

namespace audio_collection {

/// @brief Желаемый альбом в списке желаний.
class WishlistItem {
public:
    /// @brief Создаёт желаемый альбом.
    /// @param price Цена.
    /// @param album_title Название альбома.
    /// @param priority Приоритет (1–5).
    WishlistItem(int price, std::string album_title, int priority);

    /// @brief Проверяет срочность желания.
    /// @return `true`, если приоритет не выше 2.
    [[nodiscard]] bool is_urgent() const;

    /// @brief Применяет скидку к цене.
    /// @param percent Процент.
    /// @return `true`, если скидка применена.
    bool apply_discount(int percent);

    /// @brief Проверяет, относится ли желание к альбому.
    /// @param album_title Название альбома.
    /// @return `true`, если названия совпадают без учёта регистра.
    [[nodiscard]] bool is_for_album(const std::string& album_title) const;

    /// @brief Возвращает текущую цену желания.
    /// @return Цена после скидок.
    [[nodiscard]] int current_price() const;

    /// @brief Проверяет, относятся ли желания к одному альбому.
    /// @param other Другой объект того же класса.
    /// @return `true`, если названия альбомов совпадают.
    [[nodiscard]] bool same_album_as(const WishlistItem& other) const;

private:
    std::string album_title_; ///< Название желаемого альбома.
    int price_;               ///< Цена альбома.
    int priority_;            ///< Приоритет желания (1–5).
};

} // namespace audio_collection
