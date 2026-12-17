#pragma once

#include "audio_collection/StorageFolder.h"

#include <string>
#include <vector>

namespace audio_collection {

/// @brief Устройство хранения с набором папок.
class StorageDevice {
public:
    /// @brief Создаёт пустое устройство хранения.
    /// @param name Имя.
    /// @param capacity_mb Ёмкость в мегабайтах.
    StorageDevice(std::string name, int capacity_mb);

    /// @brief Добавляет папку, если она помещается в ёмкость устройства.
    /// @param folder Папка.
    /// @return `true`, если папка добавлена.
    bool add_folder(const StorageFolder& folder);

    /// @brief Суммирует свободное место всех папок.
    /// @return Общее свободное место в мегабайтах.
    [[nodiscard]] int total_free_mb() const;

    /// @brief Сравнивает имя устройства без учёта регистра.
    /// @param name Имя.
    /// @return `true`, если имена совпадают.
    [[nodiscard]] bool named(const std::string& name) const;

private:
    std::string name_;                   ///< Имя устройства.
    int capacity_mb_;                    ///< Общая ёмкость устройства в мегабайтах.
    std::vector<StorageFolder> folders_; ///< Папки на устройстве.
};

} // namespace audio_collection
