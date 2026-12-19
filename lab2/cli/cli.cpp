#include "cli.h"

#include "audio_collection/Album.h"
#include "audio_collection/AppSettings.h"
#include "audio_collection/Artist.h"
#include "audio_collection/AudioFile.h"
#include "audio_collection/AudioFormat.h"
#include "audio_collection/Backup.h"
#include "audio_collection/BackupPolicy.h"
#include "audio_collection/Bookmark.h"
#include "audio_collection/Duration.h"
#include "audio_collection/EqualizerPreset.h"
#include "audio_collection/FormatConverter.h"
#include "audio_collection/Genre.h"
#include "audio_collection/ImportJob.h"
#include "audio_collection/Library.h"
#include "audio_collection/ListeningStats.h"
#include "audio_collection/Notification.h"
#include "audio_collection/PlayHistory.h"
#include "audio_collection/PlaybackSession.h"
#include "audio_collection/Player.h"
#include "audio_collection/Playlist.h"
#include "audio_collection/PlaylistEntry.h"
#include "audio_collection/Purchase.h"
#include "audio_collection/Rating.h"
#include "audio_collection/Recommendation.h"
#include "audio_collection/RecommendationEngine.h"
#include "audio_collection/Review.h"
#include "audio_collection/SearchEngine.h"
#include "audio_collection/SearchQuery.h"
#include "audio_collection/ShareLink.h"
#include "audio_collection/SmartPlaylist.h"
#include "audio_collection/StorageDevice.h"
#include "audio_collection/StorageFolder.h"
#include "audio_collection/Store.h"
#include "audio_collection/Subscription.h"
#include "audio_collection/TagEditor.h"
#include "audio_collection/Track.h"
#include "audio_collection/VolumeNormalizer.h"
#include "audio_collection/Wishlist.h"
#include "audio_collection/WishlistItem.h"

#include <cstddef>
#include <istream>
#include <ostream>
#include <sstream>
#include <string>
#include <string_view>

namespace cli {
namespace {

constexpr int kChoiceExit = 0;
constexpr int kChoiceCatalog = 1;
constexpr int kChoiceStorage = 2;
constexpr int kChoicePlayback = 3;
constexpr int kChoiceCollector = 4;
constexpr int kChoiceSearch = 5;
constexpr int kChoiceServices = 6;
constexpr int kEofChoice = -2;
constexpr int kInvalidChoice = -1;
constexpr int kCurrentYear = 2026;
constexpr int kDurationMinutes = 3;
constexpr int kDurationSeconds = 30;
constexpr int kFlacBitrate = 900;
constexpr int kDebutYear = 2001;
constexpr int kAlbumYear = 2020;
constexpr int kRatingStars = 5;
constexpr int kGenrePopularity = 80;
constexpr int kMp3Bitrate = 320;
constexpr int kLibraryYear = 2022;
constexpr long long kFileBytes = 5LL * 1024LL * 1024LL;
constexpr int kFolderCapacityMb = 100;
constexpr int kReservedMb = 20;
constexpr int kDeviceCapacityMb = 500;
constexpr int kTrackOneMinutes = 2;
constexpr int kTrackTwoMinutes = 3;
constexpr int kCreatedYear = 2024;
constexpr int kSmartMinStars = 4;
constexpr int kInitialVolume = 70;
constexpr int kUpdatedVolume = 80;
constexpr double kBassGainDb = 4.0;
constexpr double kTrebleGainDb = 1.0;
constexpr int kEveningMinute = 1100;
constexpr int kBookmarkSecond = 65;
constexpr int kHistoryLimit = 2;
constexpr double kStoreScore = 4.5;
constexpr int kAlbumPrice = 1200;
constexpr int kDiscountPercent = 10;
constexpr int kRefundPercent = 50;
constexpr int kSubscriptionPrice = 300;
constexpr int kSubscriptionMonths = 3;
constexpr int kListenMinutes = 90;
constexpr double kRecommendationScore = 0.8;
constexpr double kEngineThreshold = 0.7;
constexpr double kScoreIncrease = 0.5;
constexpr int kRequestedResults = 10;
constexpr int kMaxResults = 3;
constexpr int kMinSearchDuration = 100;
constexpr int kDefaultVolume = 70;
constexpr int kNewDefaultVolume = 85;
constexpr int kExpiresDays = 7;
constexpr int kExpiredAfterDays = 8;
constexpr int kExtendDays = 3;
constexpr int kBackupInterval = 7;
constexpr int kBackupCopies = 4;
constexpr int kExistingCopies = 3;
constexpr int kCompressFiles = 12;
constexpr int kConversionFiles = 2;

constexpr std::string_view kMenu = "=== Лабораторная работа №2: Аудио коллекция ===\n"
                                   "Главное меню:\n"
                                   "1. Каталог: треки, альбомы и оценки\n"
                                   "2. Библиотека, хранение и импорт\n"
                                   "3. Плейлисты и воспроизведение\n"
                                   "4. Покупки, подписки и рекомендации\n"
                                   "5. Поиск, теги и настройки\n"
                                   "6. Сервисы: ссылки, конвертация и уведомления\n"
                                   "0. Выход\n"
                                   "Ваш выбор: ";
constexpr std::string_view kGoodbye = "Работа завершена.";
constexpr std::string_view kUnknownChoice = "Неизвестный пункт меню.";

std::string yes_no(bool value) {
    const std::string word = value ? "да" : "нет";
    return word;
}

std::string catalog_summary() {
    const audio_collection::Genre genre("Rock", kGenrePopularity, "Гитара и барабаны");
    const audio_collection::Duration duration(kDurationMinutes, kDurationSeconds);
    const audio_collection::AudioFormat format("FLAC", kFlacBitrate, true);
    const audio_collection::Artist artist("The Band", kDebutYear, "UK");
    const audio_collection::Track track("Night Drive", duration, format, genre);
    audio_collection::Album album("Midnight", kAlbumYear, artist);
    album.add_track(track);
    const audio_collection::Rating rating(track, kRatingStars, "Отличный трек");
    const std::string album_line = "Альбом: треков " + std::to_string(album.track_count()) + ", всего секунд " +
                                   std::to_string(album.total_duration());
    return "Трек: Night Drive, " + std::to_string(track.duration_seconds()) + " с; " + format.summary() +
           "\nИсполнитель: " + artist.profile(kCurrentYear) + "\n" + album_line +
           "\nОценка положительная: " + yes_no(rating.is_positive()) + "; жанр: " + genre.describe();
}

std::string storage_library_line() {
    const audio_collection::Genre genre("Rock", kGenrePopularity, "Гитара и барабаны");
    const audio_collection::Duration duration(kDurationMinutes, kDurationSeconds);
    const audio_collection::AudioFormat format("MP3", kMp3Bitrate, false);
    const audio_collection::Artist artist("The Band", kDebutYear, "UK");
    const audio_collection::Track track_one("Night Drive", duration, format, genre);
    const audio_collection::Track track_two("Dawn", duration, format, genre);
    audio_collection::Album album("Midnight", kAlbumYear, artist);
    album.add_track(track_one);
    album.add_track(track_two);
    audio_collection::Library library("Home", kLibraryYear);
    library.add_album(album);
    const std::string counts = std::to_string(library.album_count()) + "/" + std::to_string(library.total_tracks());
    return "Библиотека Home: альбомов/треков " + counts +
           ", размер трека положителен: " + yes_no(track_one.estimated_size_kb() > 0);
}

std::string storage_device_summary() {
    const audio_collection::Duration duration(kDurationMinutes, kDurationSeconds);
    const audio_collection::Genre genre("Rock", kGenrePopularity, "Гитара и барабаны");
    const audio_collection::AudioFormat format("MP3", kMp3Bitrate, false);
    const audio_collection::Track track("Night Drive", duration, format, genre);
    const audio_collection::AudioFile file("/music/night.mp3", kFileBytes, track, format);
    audio_collection::StorageFolder folder("/music", kFolderCapacityMb);
    folder.reserve(kReservedMb);
    audio_collection::StorageDevice device("SSD", kDeviceCapacityMb);
    device.add_folder(folder);
    audio_collection::Backup backup("Weekly", device);
    backup.register_file(file);
    audio_collection::ImportJob import_job("/imports");
    import_job.record_import(true);
    import_job.record_import(false);
    return "Папка /music: свободно " + std::to_string(folder.free_space_mb()) +
           " МБ, файл влезает: " + yes_no(folder.can_store(file)) +
           "\nРезервная копия Weekly пустая: " + yes_no(backup.is_empty()) + ", импорт успешен на " +
           std::to_string(import_job.success_rate()) + "%";
}

std::string playback_playlist_line() {
    const audio_collection::Duration first_duration(kTrackOneMinutes, 0);
    const audio_collection::Duration second_duration(kTrackTwoMinutes, 0);
    const audio_collection::Genre genre("Rock", kGenrePopularity, "Гитара и барабаны");
    const audio_collection::AudioFormat format("FLAC", kFlacBitrate, true);
    const audio_collection::Track track_one("Track A", first_duration, format, genre);
    const audio_collection::Track track_two("Track B", second_duration, format, genre);
    audio_collection::Playlist playlist("Road", kCreatedYear);
    playlist.add_entry(audio_collection::PlaylistEntry(track_one, 1));
    playlist.add_entry(audio_collection::PlaylistEntry(track_two, 2));
    const audio_collection::SmartPlaylist smart("Favorites", kSmartMinStars, "Rock");
    return "Плейлист: " + playlist.playlist_info() + ", секунд " + std::to_string(playlist.total_seconds()) +
           "\nУмный плейлист Favorites принимает трек: " + yes_no(smart.accepts(kRatingStars, "Rock"));
}

std::string playback_player_summary() {
    const audio_collection::Duration first_duration(kTrackOneMinutes, 0);
    const audio_collection::Duration second_duration(kTrackTwoMinutes, 0);
    const audio_collection::Genre genre("Rock", kGenrePopularity, "Гитара и барабаны");
    const audio_collection::AudioFormat format("FLAC", kFlacBitrate, true);
    const audio_collection::Track track_one("Track A", first_duration, format, genre);
    const audio_collection::Track track_two("Track B", second_duration, format, genre);
    audio_collection::Player player(kInitialVolume);
    player.add_to_queue(track_one);
    player.add_to_queue(track_two);
    const bool started = player.start_playback().duration_seconds() == first_duration.total_seconds();
    const bool skipped = player.skip_to_next();
    const bool volume_changed = player.set_volume(kUpdatedVolume);
    player.enable_equalizer(audio_collection::EqualizerPreset(kBassGainDb, "Bass Boost", kTrebleGainDb));
    player.disable_equalizer();
    return "Плеер: старт с первого трека: " + yes_no(started) + ", переход: " + yes_no(skipped) +
           ", громкость изменена: " + yes_no(volume_changed);
}

std::string playback_session_summary() {
    const audio_collection::Duration duration(kTrackOneMinutes, 0);
    audio_collection::PlaybackSession session(kEveningMinute);
    session.record_play(duration);
    audio_collection::PlayHistory history(kHistoryLimit);
    history.add_play(duration);
    history.add_play(duration);
    const audio_collection::Bookmark bookmark("Припев", kBookmarkSecond, "Любимая часть");
    return "Сеанс вечерний: " + yes_no(session.starts_in_evening()) + ", средний трек " +
           std::to_string(static_cast<int>(session.average_track_seconds())) +
           " с, история заполнена: " + yes_no(history.is_full()) + "\nЗакладка: " + bookmark.caption();
}

std::string collector_store_summary() {
    const audio_collection::Duration duration(kDurationMinutes, kDurationSeconds);
    const audio_collection::Genre genre("Rock", kGenrePopularity, "Гитара и барабаны");
    const audio_collection::AudioFormat format("FLAC", kFlacBitrate, true);
    const audio_collection::Artist artist("The Band", kDebutYear, "UK");
    const audio_collection::Track track("Night Drive", duration, format, genre);
    audio_collection::Album album("Midnight", kAlbumYear, artist);
    album.add_track(track);
    audio_collection::Store store("MusicHub", kStoreScore, "RU");
    store.add_album(album);
    audio_collection::WishlistItem item(kAlbumPrice, "Midnight", 1);
    item.apply_discount(kDiscountPercent);
    audio_collection::Wishlist wishlist("Alex", kCreatedYear);
    wishlist.add_item(item);
    const audio_collection::Purchase purchase(store, album, kAlbumPrice);
    const std::string price = std::to_string(wishlist.total_price());
    return "Магазин MusicHub надёжен: " + yes_no(store.trusted_in("RU")) + "; желание Midnight: цена " + price +
           ", срочное: " + yes_no(item.is_urgent()) + "\nПокупка дорогая: " + yes_no(purchase.is_expensive()) +
           ", возврат 50%: " + std::to_string(purchase.refund_amount(kRefundPercent));
}

std::string collector_stats_summary() {
    const audio_collection::Duration duration(kDurationMinutes, kDurationSeconds);
    const audio_collection::Genre genre("Rock", kGenrePopularity, "Гитара и барабаны");
    const audio_collection::AudioFormat format("FLAC", kFlacBitrate, true);
    const audio_collection::Artist artist("The Band", kDebutYear, "UK");
    const audio_collection::Track track("Night Drive", duration, format, genre);
    audio_collection::Album album("Midnight", kAlbumYear, artist);
    album.add_track(track);
    const audio_collection::Subscription subscription(kSubscriptionPrice, "Pro", kSubscriptionMonths);
    const audio_collection::Review review("Alex", album, "Отличный альбом!");
    audio_collection::ListeningStats stats("Rock");
    stats.record_listening(kListenMinutes);
    return "Подписка Pro оплачена: " + std::to_string(subscription.total_paid()) +
           ", отзыв длинный: " + yes_no(review.is_long()) +
           ", среднее прослушивание: " + std::to_string(static_cast<int>(stats.average_minutes_per_play())) + " мин";
}

std::string collector_recommendation_summary() {
    audio_collection::Recommendation recommendation("Midnight", kRecommendationScore, "Совпадение жанра");
    recommendation.raise_score(kScoreIncrease);
    audio_collection::RecommendationEngine engine(kEngineThreshold);
    engine.set_max_results(kMaxResults);
    engine.enable_history();
    return "Рекомендация сильная: " + yes_no(recommendation.is_strong()) +
           ", лимит: " + std::to_string(engine.limit_results(kRequestedResults)) +
           ", история: " + yes_no(engine.history_enabled());
}

std::string search_summary() {
    const audio_collection::Duration duration(kDurationMinutes, kDurationSeconds);
    const audio_collection::Genre genre("Rock", kGenrePopularity, "Гитара и барабаны");
    const audio_collection::AudioFormat format("FLAC", kFlacBitrate, true);
    const audio_collection::Artist artist("The Band", kDebutYear, "UK");
    audio_collection::Track track("Night Drive", duration, format, genre);
    audio_collection::Album album("Midnight", kAlbumYear, artist);
    album.add_track(track);
    audio_collection::Library library("Home", kLibraryYear);
    library.add_album(album);
    audio_collection::SearchEngine engine(library);
    const audio_collection::SearchQuery query("night", kMinSearchDuration, "Rock");
    const std::size_t found = engine.search(query);
    audio_collection::TagEditor editor(track);
    editor.rename_track("Night Drive 2");
    editor.assign_genre(audio_collection::Genre("Jazz", kGenrePopularity, "Импровизация"));
    return "Поиск night: найдено " + std::to_string(found) + ", поисков " + std::to_string(engine.searches_done()) +
           ", запрос подходит треку: " + yes_no(engine.last_query_matches(track)) + "\nРедактор тегов: правок " +
           std::to_string(editor.edits_done());
}

std::string settings_summary() {
    audio_collection::AppSettings settings("ru", kDefaultVolume, "light");
    const bool language_changed = settings.change_language("en");
    const bool volume_changed = settings.set_default_volume(kNewDefaultVolume);
    const bool reset_done = settings.reset_to_defaults();
    return "Настройки: язык изменён: " + yes_no(language_changed) + ", громкость изменена: " + yes_no(volume_changed) +
           ", сброс выполнен: " + yes_no(reset_done);
}

std::string services_conversion_summary() {
    const audio_collection::Duration duration(1, 0);
    audio_collection::FormatConverter converter("mp3", kMp3Bitrate);
    const long long size_bytes = converter.estimate_size_bytes(duration);
    converter.register_conversion(kConversionFiles);
    audio_collection::VolumeNormalizer normalizer(kRecommendationScore);
    const bool needs = normalizer.needs_normalization(kRecommendationScore + kScoreIncrease);
    normalizer.gain_for(kRecommendationScore + kScoreIncrease);
    return "Конвертер MP3: размер за минуту " + std::to_string(size_bytes) +
           " байт, нормализация нужна: " + yes_no(needs) +
           ", обработано: " + std::to_string(normalizer.processed_files());
}

std::string services_link_notification_summary() {
    audio_collection::ShareLink link("https://example.com/track", kExpiresDays);
    const bool expired = link.is_expired(kExpiredAfterDays);
    link.extend(kExtendDays);
    link.open();
    audio_collection::BackupPolicy policy(kBackupInterval);
    policy.set_max_copies(kBackupCopies);
    policy.enable_compression();
    audio_collection::Notification notification("Важное обновление", "Доступна новая версия!");
    const bool read_marked = notification.mark_read();
    return "Ссылка: истекла: " + yes_no(expired) + ", уведомление важное: " + yes_no(notification.is_important()) +
           ", прочитано: " + yes_no(read_marked) + "\nПолитика копий: пора: " + yes_no(policy.is_due(kBackupInterval)) +
           ", можно хранить ещё: " + yes_no(policy.can_keep_more(kExistingCopies)) +
           ", сжимать: " + yes_no(policy.should_compress(kCompressFiles));
}

} // namespace

Application::Application(std::istream& input, std::ostream& output) : input_(input), output_(output) {
}

void Application::run() {
    while (true) {
        show_menu();
        const int choice = read_choice();
        if (choice == kEofChoice) {
            break;
        }
        if (choice == kChoiceExit) {
            output_ << kGoodbye << '\n';
            break;
        }
        dispatch(choice);
    }
}

void Application::show_menu() const {
    output_ << kMenu;
}

int Application::read_choice() const {
    std::string line;
    if (!std::getline(input_, line)) {
        return kEofChoice;
    }
    std::istringstream parser(line);
    int choice = 0;
    if (!(parser >> choice)) {
        return kInvalidChoice;
    }
    parser >> std::ws;
    if (!parser.eof()) {
        return kInvalidChoice;
    }
    return choice;
}

void Application::dispatch(int choice) {
    if (choice == kChoiceCatalog) {
        run_catalog_scenario();
    } else if (choice == kChoiceStorage) {
        run_storage_scenario();
    } else if (choice == kChoicePlayback) {
        run_playback_scenario();
    } else if (choice == kChoiceCollector) {
        run_collector_scenario();
    } else if (choice == kChoiceSearch) {
        run_search_scenario();
    } else if (choice == kChoiceServices) {
        run_services_scenario();
    } else {
        output_ << kUnknownChoice << '\n';
    }
}

void Application::run_catalog_scenario() {
    output_ << catalog_summary() << '\n';
}

void Application::run_storage_scenario() {
    output_ << storage_library_line() << '\n' << storage_device_summary() << '\n';
}

void Application::run_playback_scenario() {
    output_ << playback_playlist_line() << '\n'
            << playback_player_summary() << '\n'
            << playback_session_summary() << '\n';
}

void Application::run_collector_scenario() {
    output_ << collector_store_summary() << '\n'
            << collector_stats_summary() << '\n'
            << collector_recommendation_summary() << '\n';
}

void Application::run_search_scenario() {
    output_ << search_summary() << '\n' << settings_summary() << '\n';
}

void Application::run_services_scenario() {
    output_ << services_conversion_summary() << '\n' << services_link_notification_summary() << '\n';
}

} // namespace cli
