#pragma once

#include <cstddef>
#include <string>

namespace audio_collection {

class Library;

/// @brief Коллекционер аудиозаписей.
class Collector {
public:
    /// @brief Создаёт коллекционера.
    /// @param name Имя.
    /// @param library Библиотека.
    /// @param email Адрес электронной почты.
    Collector(std::string name, const Library& library, std::string email);

    /// @brief Меняет адрес почты, если он корректен.
    /// @param email Адрес электронной почты.
    /// @return `true`, если адрес изменён.
    bool change_email(const std::string& email);

    /// @brief Считает альбомы в библиотеке коллекционера.
    /// @return Число альбомов.
    [[nodiscard]] std::size_t count_albums() const;

    /// @brief Формирует контактную строку коллекционера.
    /// @return Строка с именем и почтой.
    [[nodiscard]] std::string contact_line() const;

private:
    std::string name_;       ///< Имя коллекционера.
    std::string email_;      ///< Адрес электронной почты.
    const Library& library_; ///< Библиотека коллекционера.
};

} // namespace audio_collection
