#pragma once

#include <string>

namespace audio_collection {

class Album;

/// @brief Отзыв на альбом.
class Review {
public:
    /// @brief Создаёт отзыв.
    /// @param author Автор отзыва.
    /// @param album Альбом.
    /// @param text Текст.
    Review(std::string author, const Album& album, std::string text);

    /// @brief Считает слова в отзыве.
    /// @return Число слов.
    [[nodiscard]] int word_count() const;

    /// @brief Проверяет, является ли отзыв подробным.
    /// @return `true`, если слов не меньше 30.
    [[nodiscard]] bool is_long() const;

    /// @brief Проверяет автора и альбом отзыва.
    /// @param album Альбом.
    /// @param author Автор отзыва.
    /// @return `true`, если отзыв относится к указанному альбому и автору.
    [[nodiscard]] bool is_review_of(const Album& album, const std::string& author) const;

private:
    std::string author_; ///< Автор отзыва.
    const Album& album_; ///< Альбом, к которому относится отзыв.
    std::string text_;   ///< Текст отзыва.
};

} // namespace audio_collection
