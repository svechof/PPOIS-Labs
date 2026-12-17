#pragma once

#include <string>

namespace audio_collection {

class Duration;

/// @brief Конвертер аудиоформатов.
class FormatConverter {
public:
    /// @brief Создаёт конвертер с проверкой формата и битрейта.
    /// @param target_format_name Имя целевого формата.
    /// @param target_bitrate_kbps Целевой битрейт в кбит/с.
    /// @throws UnsupportedFormatException Если формат не поддерживается.
    /// @throws InvalidBitrateException Если битрейт не положителен.
    FormatConverter(std::string target_format_name, int target_bitrate_kbps);

    /// @brief Оценивает размер результата конвертации.
    /// @param duration Длительность.
    /// @return Размер в байтах.
    [[nodiscard]] long long estimate_size_bytes(const Duration& duration) const;

    /// @brief Учитывает выполненную конвертацию.
    /// @param files Число файлов.
    /// @return `true`, если счётчик изменён.
    bool register_conversion(int files);

    /// @brief Проверяет целевой формат конвертера.
    /// @param format_name Имя формата.
    /// @return `true`, если форматы совпадают без учёта регистра.
    [[nodiscard]] bool targets_format(const std::string& format_name) const;

private:
    std::string target_format_name_; ///< Имя целевого формата.
    int converted_count_ = 0;        ///< Число сконвертированных файлов.
    int target_bitrate_kbps_;        ///< Целевой битрейт в кбит/с.
};

} // namespace audio_collection
