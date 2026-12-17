#pragma once

#include <cctype>
#include <cstddef>
#include <string>
#include <string_view>

/// @brief Вспомогательные функции домена «Аудио коллекция».
namespace audio_collection::detail {

/// @brief Приводит символ к нижнему регистру.
/// @param symbol Исходный символ.
/// @return Символ в нижнем регистре.
inline char lower_char(char symbol) {
    const int code = std::tolower(static_cast<unsigned char>(symbol));
    return static_cast<char>(code);
}

/// @brief Сравнивает строки без учёта регистра.
/// @param lhs Первая строка.
/// @param rhs Вторая строка.
/// @return `true`, если строки совпадают без учёта регистра.
inline bool equals_ignore_case(std::string_view lhs, std::string_view rhs) {
    if (lhs.size() != rhs.size()) {
        return false;
    }
    for (std::size_t index = 0; index < lhs.size(); ++index) {
        if (lower_char(lhs[index]) != lower_char(rhs[index])) {
            return false;
        }
    }
    return true;
}

/// @brief Проверяет, содержит ли строка подстроку без учёта регистра.
/// @param text Проверяемая строка.
/// @param fragment Искомая подстрока.
/// @return `true`, если подстрока найдена.
inline bool contains_ignore_case(std::string_view text, std::string_view fragment) {
    if (fragment.empty()) {
        return true;
    }
    if (fragment.size() > text.size()) {
        return false;
    }
    const std::size_t last_start = text.size() - fragment.size();
    for (std::size_t start = 0; start <= last_start; ++start) {
        const std::string_view part = text.substr(start, fragment.size());
        if (equals_ignore_case(part, fragment)) {
            return true;
        }
    }
    return false;
}

/// @brief Проверяет, заканчивается ли строка суффиксом без учёта регистра.
/// @param text Проверяемая строка.
/// @param suffix Искомый суффикс.
/// @return `true`, если строка заканчивается суффиксом.
inline bool ends_with_ignore_case(std::string_view text, std::string_view suffix) {
    if (suffix.size() > text.size()) {
        return false;
    }
    const std::string_view tail = text.substr(text.size() - suffix.size());
    return equals_ignore_case(tail, suffix);
}

/// @brief Проверяет, является ли символ буквой или цифрой.
/// @param symbol Проверяемый символ.
/// @return `true` для букв и цифр.
inline bool is_word_char(char symbol) {
    return std::isalnum(static_cast<unsigned char>(symbol)) != 0;
}

/// @brief Считает слова в строке; словом считается последовательность букв и цифр.
/// @param text Исходная строка.
/// @return Количество слов.
inline int count_words(std::string_view text) {
    int words = 0;
    bool inside_word = false;
    for (const char symbol : text) {
        const bool is_letter = is_word_char(symbol);
        if (is_letter && !inside_word) {
            ++words;
        }
        inside_word = is_letter;
    }
    return words;
}

/// @brief Ищет слово в строке без учёта регистра.
/// @param text Исходная строка.
/// @param word Искомое слово.
/// @return `true`, если слово встречается как отдельное слово.
inline bool contains_word(std::string_view text, const std::string& word) {
    if (word.empty()) {
        return false;
    }
    std::size_t index = 0;
    while (index < text.size()) {
        if (!is_word_char(text[index])) {
            ++index;
            continue;
        }
        const std::size_t start = index;
        while (index < text.size() && is_word_char(text[index])) {
            ++index;
        }
        const std::string_view token = text.substr(start, index - start);
        if (equals_ignore_case(token, word)) {
            return true;
        }
    }
    return false;
}

/// @brief Проверяет, начинается ли строка с префикса без учёта регистра.
/// @param text Проверяемая строка.
/// @param prefix Искомый префикс.
/// @return `true`, если строка начинается с префикса.
inline bool starts_with_ignore_case(std::string_view text, std::string_view prefix) {
    if (prefix.size() > text.size()) {
        return false;
    }
    return equals_ignore_case(text.substr(0, prefix.size()), prefix);
}

} // namespace audio_collection::detail
