#pragma once

#include <string>

namespace audio_collection {

class Track;

/// @brief Текст песни с привязкой к треку.
class Lyrics {
public:
    /// @brief Создаёт текст песни.
    /// @param text Текст.
    /// @param track Трек.
    /// @param language Язык.
    Lyrics(std::string text, const Track& track, std::string language);

    /// @brief Считает слова в тексте песни.
    /// @return Число слов.
    [[nodiscard]] int word_count() const;

    /// @brief Ищет слово в тексте без учёта регистра.
    /// @param word Искомое слово.
    /// @return `true`, если слово встречается.
    [[nodiscard]] bool contains_word(const std::string& word) const;

    /// @brief Проверяет, успевает ли текст прозвучать за длительность трека.
    /// @return `true`, если расчётное время чтения не превышает трек.
    [[nodiscard]] bool fits_track_duration() const;

    /// @brief Проверяет язык текста.
    /// @param language Язык.
    /// @return `true`, если языки совпадают без учёта регистра.
    [[nodiscard]] bool is_in_language(const std::string& language) const;

private:
    const Track& track_;   ///< Трек, к которому относится текст.
    std::string text_;     ///< Текст песни.
    std::string language_; ///< Язык текста.
};

} // namespace audio_collection
