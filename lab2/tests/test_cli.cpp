#include "cli.h"

#include <gtest/gtest.h>
#include <sstream>
#include <string>

namespace {

std::string run_cli(const std::string& input) {
    std::istringstream input_stream(input);
    std::ostringstream output_stream;
    cli::Application application(input_stream, output_stream);
    application.run();
    return output_stream.str();
}

void expect_contains(const std::string& text, const std::string& fragment) {
    EXPECT_NE(text.find(fragment), std::string::npos) << "Не найдено: " << fragment << "\n" << text;
}

TEST(CliTest, CatalogScenario) {
    const std::string output = run_cli("1\n0\n");
    expect_contains(output, "=== Лабораторная работа №2: Аудио коллекция ===");
    expect_contains(output, "Трек: Night Drive, 210 с");
    expect_contains(output, "FLAC, 900 kbps, lossless, high quality");
    expect_contains(output, "Оценка положительная: да");
    expect_contains(output, "Работа завершена.");
}

TEST(CliTest, StorageScenario) {
    const std::string output = run_cli("2\n0\n");
    expect_contains(output, "Библиотека Home: альбомов/треков 1/2");
    expect_contains(output, "свободно 80 МБ");
    expect_contains(output, "Резервная копия Weekly пустая: нет");
    expect_contains(output, "импорт успешен на 50%");
}

TEST(CliTest, PlaybackScenario) {
    const std::string output = run_cli("3\n0\n");
    expect_contains(output, "Плейлист: Road (2024), записей: 2, секунд 300");
    expect_contains(output, "Умный плейлист Favorites принимает трек: да");
    expect_contains(output, "Плеер: старт с первого трека: да, переход: да, громкость изменена: да");
    expect_contains(output, "Сеанс вечерний: да");
    expect_contains(output, "Закладка: Припев — Любимая часть");
}

TEST(CliTest, CollectorScenario) {
    const std::string output = run_cli("4\n0\n");
    expect_contains(output, "Магазин MusicHub надёжен: да");
    expect_contains(output, "желание Midnight: цена 1080, срочное: да");
    expect_contains(output, "возврат 50%: 600");
    expect_contains(output, "Подписка Pro оплачена: 900");
    expect_contains(output, "Рекомендация сильная: да, лимит: 3, история: да");
}

TEST(CliTest, SearchScenario) {
    const std::string output = run_cli("5\n0\n");
    expect_contains(output, "Поиск night: найдено 1, поисков 1");
    expect_contains(output, "запрос подходит треку: нет");
    expect_contains(output, "Редактор тегов: правок 2");
    expect_contains(output, "Настройки: язык изменён: да, громкость изменена: да, сброс выполнен: да");
}

TEST(CliTest, ServicesScenario) {
    const std::string output = run_cli("6\n0\n");
    expect_contains(output, "Конвертер MP3: размер за минуту 2400000 байт");
    expect_contains(output, "нормализация нужна: да, обработано: 1");
    expect_contains(output, "Ссылка: истекла: да, уведомление важное: да, прочитано: да");
    expect_contains(output, "Политика копий: пора: да, можно хранить ещё: да, сжимать: да");
}

TEST(CliTest, InvalidChoiceHandling) {
    const std::string output = run_cli("abc\n9\n0\n");
    expect_contains(output, "Неизвестный пункт меню.");
    expect_contains(output, "Работа завершена.");
    const std::string extra_tokens = run_cli("1 2\n0\n");
    expect_contains(extra_tokens, "Неизвестный пункт меню.");
}

TEST(CliTest, EndOfInputStopsApplication) {
    const std::string output = run_cli("");
    expect_contains(output, "=== Лабораторная работа №2: Аудио коллекция ===");
    EXPECT_EQ(output.find("Работа завершена."), std::string::npos);
}

} // namespace
