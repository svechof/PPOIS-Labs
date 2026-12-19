#pragma once

#include <string>

namespace audio_collection {

/// @brief Задание импорта файлов в библиотеку.
class ImportJob {
public:
    /// @brief Создаёт задание импорта из указанного источника.
    /// @param source_path Путь к источнику импорта.
    explicit ImportJob(std::string source_path);

    /// @brief Учитывает результат импорта одного файла.
    /// @param succeeded Признак успешного импорта.
    void record_import(bool succeeded);

    /// @brief Вычисляет долю успешных импортов.
    /// @return Процент успешных импортов.
    /// @throws ImportFailedException Если ни один файл не импортирован.
    [[nodiscard]] int success_rate() const;

    /// @brief Сравнивает путь источника без учёта регистра.
    /// @param path Путь.
    /// @return `true`, если пути совпадают.
    [[nodiscard]] bool matches_source(const std::string& path) const;

private:
    std::string source_path_; ///< Путь к источнику импорта.
    int imported_count_ = 0;  ///< Число успешно импортированных файлов.
    int failed_count_ = 0;    ///< Число неудачных попыток импорта.
};

} // namespace audio_collection
