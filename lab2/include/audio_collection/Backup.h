#pragma once

#include <string>

namespace audio_collection {

class AudioFile;
class StorageDevice;

/// @brief Резервная копия файлов на устройстве.
class Backup {
public:
    /// @brief Создаёт пустую резервную копию.
    /// @param name Имя.
    /// @param device Устройство хранения.
    Backup(std::string name, const StorageDevice& device);

    /// @brief Добавляет файл в копию, если на устройстве хватает места.
    /// @param file Аудиофайл.
    /// @return `true`, если файл добавлен.
    /// @throws InsufficientStorageException Если на устройстве недостаточно свободного места.
    bool register_file(const AudioFile& file);

    /// @brief Проверяет, пуста ли резервная копия.
    /// @return `true`, если в копии нет файлов.
    [[nodiscard]] bool is_empty() const;

    /// @brief Сравнивает название копии без учёта регистра.
    /// @param name Имя.
    /// @return `true`, если названия совпадают.
    [[nodiscard]] bool named(const std::string& name) const;

private:
    std::string name_;            ///< Название резервной копии.
    const StorageDevice& device_; ///< Устройство хранения копии.
    int file_count_ = 0;          ///< Число файлов в копии.
    int used_mb_ = 0;             ///< Занятое копией место в мегабайтах.
};

} // namespace audio_collection
