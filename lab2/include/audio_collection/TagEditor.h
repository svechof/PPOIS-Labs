#pragma once

#include <string>

namespace audio_collection {

class Genre;
class Track;

/// @brief Редактор тегов трека.
class TagEditor {
public:
    /// @brief Создаёт редактор для указанного трека.
    /// @param track Трек.
    explicit TagEditor(Track& track);

    /// @brief Переименовывает трек и учитывает правку.
    /// @param title Название.
    /// @return `true`, если название изменилось.
    bool rename_track(const std::string& title);

    /// @brief Назначает треку жанр и учитывает правку.
    /// @param genre Жанр.
    /// @return `true`, если жанр изменился.
    bool assign_genre(const Genre& genre);

    /// @brief Возвращает число успешных правок.
    /// @return Число правок.
    [[nodiscard]] int edits_done() const;

private:
    Track& track_;         ///< Редактируемый трек.
    int edited_count_ = 0; ///< Число успешных правок.
};

} // namespace audio_collection
