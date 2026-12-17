#pragma once

#include <string>

namespace audio_collection {

/// @brief Обложка альбома или трека.
class CoverArt {
public:
    /// @brief Создаёт обложку.
    /// @param width_px Ширина в пикселях.
    /// @param file_path Путь к файлу обложки.
    /// @param height_px Высота в пикселях.
    CoverArt(int width_px, std::string file_path, int height_px);

    /// @brief Проверяет квадратность обложки.
    /// @return `true`, если ширина равна высоте.
    [[nodiscard]] bool is_square() const;

    /// @brief Проверяет высокое разрешение обложки.
    /// @return `true`, если обе стороны не меньше 1000 пикселей.
    [[nodiscard]] bool is_high_resolution() const;

    /// @brief Проверяет поддерживаемое расширение файла.
    /// @return `true` для png, jpg и jpeg.
    [[nodiscard]] bool is_supported_image() const;

private:
    std::string file_path_; ///< Путь к файлу обложки.
    int width_px_;          ///< Ширина в пикселях.
    int height_px_;         ///< Высота в пикселях.
};

} // namespace audio_collection
