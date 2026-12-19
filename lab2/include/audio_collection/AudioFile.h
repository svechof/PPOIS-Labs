#pragma once

#include "audio_collection/AudioFormat.h"

#include <string>

namespace audio_collection {

class Track;

/// @brief Аудиофайл на носителе.
class AudioFile {
public:
    /// @brief Создаёт описание аудиофайла.
    /// @param path Путь.
    /// @param size_bytes Размер в байтах.
    /// @param track Трек.
    /// @param format Аудиоформат.
    AudioFile(std::string path, long long size_bytes, const Track& track, AudioFormat format);

    /// @brief Сравнивает размеры двух файлов.
    /// @param other Другой объект того же класса.
    /// @return `true`, если файл больше другого.
    [[nodiscard]] bool is_larger_than(const AudioFile& other) const;

    /// @brief Проверяет, хранится ли файл без потерь.
    /// @return `true`, если формат без потерь.
    [[nodiscard]] bool is_lossless() const;

    /// @brief Проверяет, помещается ли файл в заданный объём.
    /// @param capacity_mb Ёмкость в мегабайтах.
    /// @return `true`, если файл помещается.
    [[nodiscard]] bool fits_into(int capacity_mb) const;
    /// @brief Возвращает размер файла, округлённый вверх до мегабайта.
    /// @return Размер в мегабайтах.
    [[nodiscard]] int size_mb() const;

    /// @brief Проверяет расширение файла.
    /// @param extension Расширение файла.
    /// @return `true`, если путь заканчивается расширением.
    [[nodiscard]] bool has_extension(const std::string& extension) const;

    /// @brief Проверяет привязку файла к треку.
    /// @param track Трек.
    /// @return `true`, если файл относится к указанному треку.
    [[nodiscard]] bool belongs_to(const Track& track) const;

private:
    std::string path_;     ///< Путь к файлу.
    long long size_bytes_; ///< Размер файла в байтах.
    const Track& track_;   ///< Трек, которому соответствует файл.
    AudioFormat format_;   ///< Формат файла.
};

} // namespace audio_collection
