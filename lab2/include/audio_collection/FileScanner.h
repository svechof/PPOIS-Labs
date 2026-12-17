#pragma once

#include <string>
#include <vector>

namespace audio_collection {

/// @brief Сканер аудиофайлов в корневой папке.
class FileScanner {
public:
    /// @brief Создаёт сканер с заданным корнем и списком расширений.
    /// @param root_path Корневой путь.
    /// @param supported_extensions Поддерживаемые расширения.
    FileScanner(std::string root_path, std::vector<std::string> supported_extensions);

    /// @brief Регистрирует файл, если его расширение поддерживается.
    /// @param path Путь.
    /// @return `true`, если файл учтён.
    bool register_file(const std::string& path);

    /// @brief Проверяет расширение файла по списку поддерживаемых.
    /// @param path Путь.
    /// @return `true`, если расширение поддерживается.
    [[nodiscard]] bool is_supported(const std::string& path) const;

    /// @brief Проверяет, лежит ли путь внутри корневой папки.
    /// @param path Путь.
    /// @return `true`, если путь начинается с корневого.
    [[nodiscard]] bool is_in_root(const std::string& path) const;

private:
    std::string root_path_;                         ///< Корневой путь сканирования.
    int scanned_count_ = 0;                         ///< Число зарегистрированных файлов.
    std::vector<std::string> supported_extensions_; ///< Поддерживаемые расширения.
};

} // namespace audio_collection
