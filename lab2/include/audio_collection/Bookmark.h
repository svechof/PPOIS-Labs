#pragma once

#include <string>

namespace audio_collection {

/// @brief Закладка на позицию в треке.
class Bookmark {
public:
    /// @brief Создаёт закладку с проверкой позиции.
    /// @param label Метка закладки.
    /// @param position_seconds Позиция в секундах.
    /// @param note Заметка.
    /// @throws InvalidBookmarkException Если позиция отрицательна.
    Bookmark(std::string label, int position_seconds, std::string note);

    /// @brief Проверяет близость двух закладок.
    /// @param other Другой объект того же класса.
    /// @param tolerance_seconds Допустимое отклонение в секундах.
    /// @return `true`, если расстояние не больше допуска.
    [[nodiscard]] bool is_near(const Bookmark& other, int tolerance_seconds) const;

    /// @brief Переносит закладку на новую позицию.
    /// @param position_seconds Позиция в секундах.
    /// @return `true`, если позиция изменилась.
    /// @throws InvalidBookmarkException Если позиция отрицательна.
    bool update_position(int position_seconds);

    /// @brief Формирует подпись закладки.
    /// @return Строка с меткой и заметкой.
    [[nodiscard]] std::string caption() const;

private:
    std::string label_;    ///< Метка закладки.
    int position_seconds_; ///< Позиция в секундах.
    std::string note_;     ///< Заметка к закладке.
};

} // namespace audio_collection
