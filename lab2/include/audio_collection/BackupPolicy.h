#pragma once

namespace audio_collection {

/// @brief Максимум копий по умолчанию.
inline constexpr int kDefaultMaxCopies = 3;

/// @brief Политика создания резервных копий.
class BackupPolicy {
public:
    /// @brief Создаёт политику резервного копирования.
    /// @param interval_days Интервал между копиями в днях.
    explicit BackupPolicy(int interval_days);

    /// @brief Проверяет, пора ли создавать новую копию.
    /// @param days_since_last_backup Число дней с последней копии.
    /// @return `true`, если интервал прошёл.
    [[nodiscard]] bool is_due(int days_since_last_backup) const;

    /// @brief Проверяет, можно ли хранить ещё одну копию.
    /// @param existing_copies Число существующих копий.
    /// @return `true`, если лимит не достигнут.
    [[nodiscard]] bool can_keep_more(int existing_copies) const;

    /// @brief Проверяет, нужно ли сжимать копию.
    /// @param file_count Число файлов в копии.
    /// @return `true`, если сжатие включено и файлов больше 10.
    [[nodiscard]] bool should_compress(int file_count) const;

    /// @brief Задаёт максимум копий, если значение положительно.
    /// @param max_copies Максимум копий.
    void set_max_copies(int max_copies);

    /// @brief Включает сжатие резервных копий.
    void enable_compression();

private:
    int interval_days_;                  ///< Интервал между копиями в днях.
    int max_copies_ = kDefaultMaxCopies; ///< Максимум хранимых копий.
    bool compress_ = false;              ///< Признак сжатия копий.
};

} // namespace audio_collection
