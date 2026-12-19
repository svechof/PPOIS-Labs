#pragma once

#include <string>

namespace audio_collection {

class Track;

/// @brief Оценка трека пользователем.
class Rating {
public:
    /// @brief Создаёт оценку с проверкой числа звёзд.
    /// @param track Трек.
    /// @param stars Оценка в звёздах (1–5).
    /// @param comment Текст комментария.
    /// @throws InvalidRatingException Если число звёзд вне диапазона 1–5.
    Rating(const Track& track, int stars, std::string comment);

    /// @brief Проверяет, является ли оценка положительной.
    /// @return `true`, если оценка не ниже 4.
    [[nodiscard]] bool is_positive() const;

    /// @brief Изменяет оценку на заданную величину.
    /// @param delta Величина изменения.
    /// @return `true`, если оценка изменилась.
    /// @throws InvalidRatingException Если новая оценка вне диапазона 1–5.
    bool change_stars(int delta);

    /// @brief Сравнивает оценки одного и того же трека.
    /// @param other Другой объект того же класса.
    /// @return `true`, если оценка выше при том же треке.
    [[nodiscard]] bool is_higher_than(const Rating& other) const;

    /// @brief Проверяет наличие комментария.
    /// @return `true`, если комментарий не пуст.
    [[nodiscard]] bool has_comment() const;

private:
    const Track& track_;  ///< Оцениваемый трек.
    int stars_;           ///< Оценка в звёздах (1–5).
    std::string comment_; ///< Текст комментария.
};

} // namespace audio_collection
