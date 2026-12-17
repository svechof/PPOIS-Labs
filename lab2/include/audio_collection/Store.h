#pragma once

#include "audio_collection/Album.h"

#include <string>
#include <vector>

namespace audio_collection {

/// @brief Музыкальный магазин с каталогом альбомов.
class Store {
public:
    /// @brief Создаёт магазин с пустым каталогом.
    /// @param name Имя.
    /// @param review_score Средняя оценка магазина.
    /// @param country Страна.
    Store(std::string name, double review_score, std::string country);

    /// @brief Добавляет альбом в каталог, если такого названия ещё нет.
    /// @param album Альбом.
    /// @return `true`, если альбом добавлен.
    bool add_album(const Album& album);

    /// @brief Ищет альбом в каталоге по названию.
    /// @param title Название.
    /// @return Указатель на альбом или nullptr.
    [[nodiscard]] const Album* find_album(const std::string& title) const;

    /// @brief Проверяет надёжность магазина в заданной стране.
    /// @param country Страна.
    /// @return `true`, если страна совпадает и оценка не ниже 4.0.
    [[nodiscard]] bool trusted_in(const std::string& country) const;

    /// @brief Сравнивает название магазина без учёта регистра.
    /// @param name Имя.
    /// @return `true`, если названия совпадают.
    [[nodiscard]] bool matches_name(const std::string& name) const;

private:
    std::string name_;           ///< Название магазина.
    std::string country_;        ///< Страна магазина.
    std::vector<Album> catalog_; ///< Каталог альбомов магазина.
    double review_score_;        ///< Средняя оценка магазина от 0 до 5.
};

} // namespace audio_collection
