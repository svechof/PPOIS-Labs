#pragma once

#include <string>

namespace audio_collection {

class Duration;

/// @brief Формат аудиофайла и его битрейт.
class AudioFormat {
public:
    /// @brief Создаёт аудиоформат с проверкой битрейта.
    /// @param name Имя.
    /// @param bitrate_kbps Битрейт в кбит/с.
    /// @param lossless Признак сжатия без потерь.
    /// @throws InvalidBitrateException Если битрейт не положителен.
    AudioFormat(std::string name, int bitrate_kbps, bool lossless);

    /// @brief Оценивает размер файла в килобайтах.
    /// @param duration Длительность.
    /// @return Размер файла в килобайтах.
    [[nodiscard]] int size_kb_for(const Duration& duration) const;

    /// @brief Формирует описание формата.
    /// @return Строка с названием, битрейтом и качеством.
    [[nodiscard]] std::string summary() const;

    /// @brief Проверяет, хранится ли формат без потерь.
    /// @return `true`, если формат без потерь.
    [[nodiscard]] bool is_lossless() const;

private:
    std::string name_; ///< Название формата.
    int bitrate_kbps_; ///< Битрейт в кбит/с.
    bool lossless_;    ///< Признак сжатия без потерь.
};

} // namespace audio_collection
