#pragma once

#include <string>
#include <string_view>

namespace audio_collection {

/// @brief Уведомление пользователя.
class Notification {
public:
    /// @brief Создаёт непрочитанное уведомление.
    /// @param title Название.
    /// @param message Текст сообщения.
    Notification(std::string title, std::string_view message);

    /// @brief Отмечает уведомление прочитанным.
    /// @return `true`, если уведомление стало прочитанным.
    bool mark_read();

    /// @brief Проверяет важность уведомления.
    /// @return `true`, если в заголовке есть слово «важно» или в тексте есть восклицательный знак.
    [[nodiscard]] bool is_important() const;

    /// @brief Формирует краткий предпросмотр уведомления.
    /// @return Строка с заголовком и текстом.
    [[nodiscard]] std::string preview() const;

private:
    std::string title_;    ///< Заголовок уведомления.
    std::string message_;  ///< Текст уведомления.
    bool is_read_ = false; ///< Признак прочитанного уведомления.
};

} // namespace audio_collection
