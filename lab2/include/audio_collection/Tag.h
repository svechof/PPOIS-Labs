#pragma once

#include <string>
#include <string_view>

namespace audio_collection {

/// @brief Тег для классификации треков.
class Tag {
public:
    /// @brief Создаёт тег.
    /// @param name Имя.
    /// @param description Описание.
    Tag(std::string name, std::string_view description);

    /// @brief Проверяет название тега и учитывает использование.
    /// @param name Имя.
    /// @return `true`, если название совпало.
    bool recognizes(const std::string& name);

    /// @brief Формирует описание тега.
    /// @return Строка с названием, описанием и счётчиком.
    [[nodiscard]] std::string summary() const;

private:
    std::string name_;        ///< Название тега.
    std::string description_; ///< Описание тега.
    int usage_count_ = 0;     ///< Сколько раз тег был распознан.
};

} // namespace audio_collection
