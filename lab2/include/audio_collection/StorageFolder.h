#pragma once

#include <string>

namespace audio_collection {

class AudioFile;

/// @brief Папка на устройстве хранения.
class StorageFolder {
public:
    /// @brief Создаёт папку хранения.
    /// @param path Путь.
    /// @param capacity_mb Ёмкость в мегабайтах.
    StorageFolder(std::string path, int capacity_mb);

    /// @brief Возвращает ёмкость папки.
    /// @return Ёмкость в мегабайтах.
    [[nodiscard]] int capacity_mb() const;

    /// @brief Вычисляет свободное место.
    /// @return Свободное место в мегабайтах.
    [[nodiscard]] int free_space_mb() const;

    /// @brief Проверяет, поместится ли файл в папку.
    /// @param file Аудиофайл.
    /// @return `true`, если свободного места достаточно.
    [[nodiscard]] bool can_store(const AudioFile& file) const;

    /// @brief Резервирует место в папке.
    /// @param megabytes Резервируемый объём в мегабайтах.
    /// @return `true`, если место зарезервировано.
    bool reserve(int megabytes);

    /// @brief Сравнивает путь папки без учёта регистра.
    /// @param path Путь.
    /// @return `true`, если пути совпадают.
    [[nodiscard]] bool matches_path(const std::string& path) const;

private:
    std::string path_; ///< Путь к папке.
    int capacity_mb_;  ///< Ёмкость папки в мегабайтах.
    int used_mb_ = 0;  ///< Занятое место в мегабайтах.
};

} // namespace audio_collection
