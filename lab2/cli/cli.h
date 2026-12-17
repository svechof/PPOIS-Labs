#pragma once

#include <iosfwd>

/// @brief Консольный интерфейс лабораторной работы №2.
/// @details Демонстрирует сценарии домена «Аудио коллекция» через меню.
namespace cli {

/// @brief Главное приложение с меню сценариев.
class Application {
public:
    /// @brief Создаёт приложение на заданных потоках.
    /// @param input Поток ввода.
    /// @param output Поток вывода.
    Application(std::istream& input, std::ostream& output);

    /// @brief Запускает цикл главного меню до выхода или конца ввода.
    void run();

private:
    /// @brief Выводит текст главного меню.
    void show_menu() const;
    /// @brief Читает пункт меню; возвращает -1 при ошибке ввода.
    [[nodiscard]] int read_choice() const;
    /// @brief Выполняет выбранный сценарий.
    void dispatch(int choice);
    /// @brief Сценарий каталога треков и альбомов.
    void run_catalog_scenario();
    /// @brief Сценарий библиотеки, хранения и импорта.
    void run_storage_scenario();
    /// @brief Сценарий плейлистов и воспроизведения.
    void run_playback_scenario();
    /// @brief Сценарий магазина, покупок и рекомендаций.
    void run_collector_scenario();
    /// @brief Сценарий поиска, тегов и настроек.
    void run_search_scenario();
    /// @brief Сценарий сервисов обмена, конвертации и уведомлений.
    void run_services_scenario();

    std::istream& input_;  ///< Поток ввода.
    std::ostream& output_; ///< Поток вывода.
};

} // namespace cli
