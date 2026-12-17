#pragma once

#include <string>

namespace audio_collection {

/// @brief Ссылка для обмена треком.
class ShareLink {
public:
    /// @brief Создаёт ссылку для обмена.
    /// @param url Адрес ссылки.
    /// @param expires_in_days Срок действия в днях.
    ShareLink(std::string url, int expires_in_days);

    /// @brief Проверяет, истёк ли срок действия ссылки.
    /// @param days_since_creation Число дней с момента создания.
    /// @return `true`, если срок истёк.
    [[nodiscard]] bool is_expired(int days_since_creation) const;

    /// @brief Продлевает срок действия ссылки.
    /// @param extra_days Дополнительные дни.
    /// @return `true`, если срок продлён.
    bool extend(int extra_days);

    /// @brief Открывает ссылку и увеличивает счётчик обращений.
    /// @return Новое число обращений.
    int open();

    /// @brief Сравнивает адрес ссылки без учёта регистра.
    /// @param url Адрес ссылки.
    /// @return `true`, если адреса совпадают.
    [[nodiscard]] bool has_url(const std::string& url) const;

private:
    std::string url_;      ///< Адрес ссылки.
    int expires_in_days_;  ///< Срок действия в днях.
    int access_count_ = 0; ///< Число открытий ссылки.
};

} // namespace audio_collection
