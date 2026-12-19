#pragma once

#include <string>

namespace audio_collection {

/// @brief Задание экспорта файлов в указанную папку.
class ExportJob {
public:
    /// @brief Создаёт задание экспорта.
    /// @param target_path Путь назначения экспорта.
    /// @param total_count Всего файлов к экспорту.
    ExportJob(std::string target_path, int total_count);

    /// @brief Продвигает экспорт на заданное число файлов.
    /// @param count Количество.
    /// @return `true`, если счётчик изменён.
    bool export_more(int count);

    /// @brief Вычисляет процент выполнения экспорта.
    /// @return Процент от 0 до 100.
    [[nodiscard]] int progress_percent() const;

    /// @brief Сравнивает путь назначения без учёта регистра.
    /// @param path Путь.
    /// @return `true`, если пути совпадают.
    [[nodiscard]] bool targets(const std::string& path) const;

private:
    std::string target_path_; ///< Путь назначения экспорта.
    int exported_count_ = 0;  ///< Число уже экспортированных файлов.
    int total_count_;         ///< Всего файлов к экспорту.
};

} // namespace audio_collection
