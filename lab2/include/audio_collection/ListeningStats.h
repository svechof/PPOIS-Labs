#pragma once

#include <string>

namespace audio_collection {

/// @brief Статистика прослушиваний пользователя.
class ListeningStats {
public:
    /// @brief Создаёт статистику с указанным любимым жанром.
    /// @param favorite_genre_name Любимый жанр.
    explicit ListeningStats(std::string favorite_genre_name);

    /// @brief Учитывает прослушивание на заданное число минут.
    /// @param minutes Количество минут.
    /// @return `true`, если запись добавлена.
    bool record_listening(int minutes);

    /// @brief Вычисляет среднюю длительность одного прослушивания.
    /// @return Среднее число минут.
    [[nodiscard]] double average_minutes_per_play() const;

    /// @brief Проверяет любимый жанр без учёта регистра.
    /// @param genre_name Название жанра.
    /// @return `true`, если жанры совпадают.
    [[nodiscard]] bool favorite_is(const std::string& genre_name) const;

private:
    int total_minutes_ = 0;           ///< Всего прослушано минут.
    int total_plays_ = 0;             ///< Всего прослушиваний.
    std::string favorite_genre_name_; ///< Любимый жанр.
};

} // namespace audio_collection
