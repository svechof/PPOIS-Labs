#pragma once

namespace audio_collection {

/// @brief Поиск дубликатов треков по схожести текстов.
class DuplicateFinder {
public:
    /// @brief Создаёт искатель дубликатов с порогом схожести.
    /// @param similarity_threshold Порог схожести от 0 до 1.
    explicit DuplicateFinder(double similarity_threshold);

    /// @brief Сравнивает пару текстов и обновляет счётчики.
    /// @param shared_words Число совпавших слов.
    /// @param total_words Общее число слов.
    /// @return `true`, если пара считается дубликатом.
    bool compare(int shared_words, int total_words);

    /// @brief Вычисляет схожесть двух текстов.
    /// @param shared_words Число совпавших слов.
    /// @param total_words Общее число слов.
    /// @return Отношение совпавших слов к общему числу от 0 до 1.
    [[nodiscard]] static double similarity(int shared_words, int total_words);

    /// @brief Вычисляет долю найденных дубликатов среди сравнённых пар.
    /// @return Доля от 0 до 1.
    [[nodiscard]] double match_share() const;

private:
    int matches_found_ = 0;       ///< Число найденных дубликатов.
    int compared_pairs_ = 0;      ///< Число сравнённых пар.
    double similarity_threshold_; ///< Порог схожести от 0 до 1.
};

} // namespace audio_collection
