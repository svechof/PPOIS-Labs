#pragma once

#include <string>

namespace audio_collection {

/// @brief Настройки приложения.
class AppSettings {
public:
    /// @brief Создаёт настройки с проверкой громкости.
    /// @param language Язык.
    /// @param default_volume Громкость по умолчанию.
    /// @param theme Оформление.
    /// @throws InvalidVolumeException Если громкость вне диапазона 0–100.
    AppSettings(std::string language, int default_volume, std::string theme);

    /// @brief Меняет язык интерфейса на поддерживаемый.
    /// @param language Язык.
    /// @return `true`, если язык изменён.
    bool change_language(const std::string& language);

    /// @brief Сбрасывает настройки к значениям по умолчанию.
    /// @return `true`, если настройки изменились.
    bool reset_to_defaults();

    /// @brief Устанавливает громкость по умолчанию.
    /// @param volume Громкость от 0 до 100.
    /// @return `true`, если громкость изменилась.
    /// @throws InvalidVolumeException Если громкость вне диапазона 0–100.
    bool set_default_volume(int volume);

    /// @brief Проверяет тему оформления без учёта регистра.
    /// @param theme Оформление.
    /// @return `true`, если тема совпадает.
    [[nodiscard]] bool uses_theme(const std::string& theme) const;

private:
    std::string language_; ///< Язык интерфейса.
    std::string theme_;    ///< Тема оформления.
    int default_volume_;   ///< Громкость по умолчанию (0–100).
};

} // namespace audio_collection
