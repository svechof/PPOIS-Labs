#include "audio_collection/Album.h"
#include "audio_collection/AppSettings.h"
#include "audio_collection/Artist.h"
#include "audio_collection/AudioFile.h"
#include "audio_collection/AudioFormat.h"
#include "audio_collection/Backup.h"
#include "audio_collection/BackupPolicy.h"
#include "audio_collection/Duration.h"
#include "audio_collection/FormatConverter.h"
#include "audio_collection/Genre.h"
#include "audio_collection/Library.h"
#include "audio_collection/Notification.h"
#include "audio_collection/SearchEngine.h"
#include "audio_collection/SearchQuery.h"
#include "audio_collection/ShareLink.h"
#include "audio_collection/StorageDevice.h"
#include "audio_collection/StorageFolder.h"
#include "audio_collection/TagEditor.h"
#include "audio_collection/Track.h"
#include "audio_collection/VolumeNormalizer.h"
#include "audio_collection/exceptions/InsufficientStorageException.h"
#include "audio_collection/exceptions/InvalidBitrateException.h"
#include "audio_collection/exceptions/InvalidVolumeException.h"
#include "audio_collection/exceptions/UnsupportedFormatException.h"

#include <cstddef>
#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

using audio_collection::Album;
using audio_collection::AppSettings;
using audio_collection::Artist;
using audio_collection::AudioFile;
using audio_collection::AudioFormat;
using audio_collection::Backup;
using audio_collection::BackupPolicy;
using audio_collection::Duration;
using audio_collection::FormatConverter;
using audio_collection::Genre;
using audio_collection::InsufficientStorageException;
using audio_collection::InvalidBitrateException;
using audio_collection::InvalidVolumeException;
using audio_collection::Library;
using audio_collection::Notification;
using audio_collection::SearchEngine;
using audio_collection::SearchQuery;
using audio_collection::ShareLink;
using audio_collection::StorageDevice;
using audio_collection::StorageFolder;
using audio_collection::TagEditor;
using audio_collection::Track;
using audio_collection::UnsupportedFormatException;
using audio_collection::VolumeNormalizer;

constexpr long long kMegabyte = 1024LL * 1024LL;

Track make_track() {
    return Track("Night Drive", Duration(2, 0), AudioFormat("FLAC", 900, true), Genre("Rock", 80, "Guitar"));
}

TEST(SearchQueryTest, Conditions) {
    const Genre rock("Rock", 80, "Guitar");
    const Genre jazz("Jazz", 50, "Improv");
    const SearchQuery query("night", 100, "Rock");
    EXPECT_FALSE(query.is_empty());
    EXPECT_TRUE(query.matches_title("Night Drive"));
    EXPECT_FALSE(query.matches_title("Day"));
    EXPECT_TRUE(query.matches_genre(rock));
    EXPECT_FALSE(query.matches_genre(jazz));
    EXPECT_TRUE(query.accepts_duration(100));
    EXPECT_FALSE(query.accepts_duration(99));
    const SearchQuery empty("", 0, "");
    EXPECT_TRUE(empty.is_empty());
    EXPECT_TRUE(empty.matches_title("Anything"));
    EXPECT_TRUE(empty.matches_genre(jazz));
    EXPECT_FALSE(SearchQuery("", 0, "").accepts_duration(-1));
}

TEST(SearchEngineTest, SearchAndHistory) {
    const Artist artist("The Band", 2001, "UK");
    const Track track = make_track();
    Album album("Midnight", 2020, artist);
    album.add_track(track);
    Library library("Home", 2022);
    library.add_album(album);
    SearchEngine engine(library);
    const SearchQuery matching("night", 100, "Rock");
    EXPECT_EQ(engine.search(matching), std::size_t{1});
    EXPECT_EQ(engine.searches_done(), 1);
    EXPECT_TRUE(engine.last_query_matches(track));
    const SearchQuery mismatching("day", 0, "");
    EXPECT_EQ(engine.search(mismatching), std::size_t{0});
    EXPECT_EQ(engine.searches_done(), 2);
    EXPECT_FALSE(engine.last_query_matches(track));
}

TEST(TagEditorTest, RenameAndGenre) {
    Track track = make_track();
    TagEditor editor(track);
    EXPECT_EQ(editor.edits_done(), 0);
    EXPECT_TRUE(editor.rename_track("New Title"));
    EXPECT_FALSE(editor.rename_track("New Title"));
    EXPECT_FALSE(editor.rename_track(""));
    EXPECT_TRUE(editor.assign_genre(Genre("Jazz", 50, "Improv")));
    EXPECT_FALSE(editor.assign_genre(Genre("Jazz", 50, "Improv")));
    EXPECT_EQ(editor.edits_done(), 2);
}

TEST(FormatConverterTest, ValidationAndConversion) {
    EXPECT_THROW(FormatConverter("bad", 320), UnsupportedFormatException);
    EXPECT_THROW(FormatConverter("mp3", 0), InvalidBitrateException);
    EXPECT_THROW(FormatConverter("mp3", -5), InvalidBitrateException);
    FormatConverter converter("mp3", 320);
    EXPECT_EQ(converter.estimate_size_bytes(Duration(1, 0)), 2400000);
    EXPECT_TRUE(converter.targets_format("MP3"));
    EXPECT_FALSE(converter.targets_format("wav"));
    EXPECT_FALSE(converter.register_conversion(0));
    EXPECT_FALSE(converter.register_conversion(-1));
    EXPECT_TRUE(converter.register_conversion(2));
    EXPECT_TRUE(converter.register_conversion(3));
}

TEST(VolumeNormalizerTest, GainAndCount) {
    VolumeNormalizer normalizer(0.8);
    EXPECT_TRUE(normalizer.needs_normalization(0.95));
    EXPECT_FALSE(normalizer.needs_normalization(0.8));
    EXPECT_DOUBLE_EQ(normalizer.gain_for(0.8), 0.0);
    EXPECT_EQ(normalizer.processed_files(), 0);
    EXPECT_LT(normalizer.gain_for(0.95), 0.0);
    EXPECT_EQ(normalizer.processed_files(), 1);
    EXPECT_DOUBLE_EQ(normalizer.gain_for(0.0), 0.0);
    EXPECT_THROW(VolumeNormalizer(-1.0), std::invalid_argument);
    EXPECT_THROW(VolumeNormalizer(0.0), std::invalid_argument);
    EXPECT_THROW(VolumeNormalizer{std::numeric_limits<double>::quiet_NaN()}, std::invalid_argument);
    EXPECT_THROW(VolumeNormalizer{std::numeric_limits<double>::infinity()}, std::invalid_argument);
}

TEST(ShareLinkTest, ExpirationAndOpening) {
    ShareLink link("https://example.com/track", 7);
    EXPECT_FALSE(link.is_expired(6));
    EXPECT_TRUE(link.is_expired(7));
    EXPECT_FALSE(link.extend(0));
    EXPECT_FALSE(link.extend(-2));
    EXPECT_TRUE(link.extend(3));
    EXPECT_FALSE(link.is_expired(9));
    EXPECT_TRUE(link.is_expired(10));
    EXPECT_EQ(link.open(), 1);
    EXPECT_EQ(link.open(), 2);
    EXPECT_TRUE(link.has_url("HTTPS://EXAMPLE.COM/TRACK"));
    EXPECT_FALSE(link.has_url("https://other"));
}

TEST(BackupTest, FilesAndCapacity) {
    StorageDevice device("SSD", 100);
    StorageFolder folder("/music", 10);
    device.add_folder(folder);
    Backup backup("Weekly", device);
    EXPECT_TRUE(backup.is_empty());
    const Track track = make_track();
    const AudioFile small("/music/small.flac", 2 * kMegabyte, track, AudioFormat("FLAC", 900, true));
    EXPECT_TRUE(backup.register_file(small));
    EXPECT_FALSE(backup.is_empty());
    const AudioFile large("/music/large.flac", 20 * kMegabyte, track, AudioFormat("FLAC", 900, true));
    EXPECT_THROW(backup.register_file(large), InsufficientStorageException);
    EXPECT_TRUE(backup.named("weekly"));
    EXPECT_FALSE(backup.named("monthly"));
}

TEST(BackupTest, AccumulatedSizeIsLimited) {
    StorageDevice device("SSD", 100);
    device.add_folder(StorageFolder("/music", 10));
    Backup backup("Weekly", device);
    const Track track = make_track();
    const AudioFile file("/music/a.flac", 2 * kMegabyte, track, AudioFormat("FLAC", 900, true));
    for (int index = 0; index < 5; ++index) {
        EXPECT_TRUE(backup.register_file(file));
    }
    EXPECT_THROW(backup.register_file(file), InsufficientStorageException);
}

TEST(BackupPolicyTest, ScheduleAndCompression) {
    BackupPolicy policy(7);
    EXPECT_FALSE(policy.is_due(6));
    EXPECT_TRUE(policy.is_due(7));
    EXPECT_TRUE(policy.can_keep_more(2));
    EXPECT_FALSE(policy.can_keep_more(3));
    policy.set_max_copies(0);
    EXPECT_FALSE(policy.can_keep_more(3));
    policy.set_max_copies(5);
    EXPECT_TRUE(policy.can_keep_more(3));
    EXPECT_FALSE(policy.should_compress(20));
    policy.enable_compression();
    EXPECT_FALSE(policy.should_compress(10));
    EXPECT_TRUE(policy.should_compress(11));
}

TEST(NotificationTest, ImportanceAndReadState) {
    const Notification important("Важное обновление", "Доступна новая версия!");
    EXPECT_TRUE(important.is_important());
    EXPECT_NE(important.preview().find("Важное обновление"), std::string::npos);
    Notification plain("Новость", "Просто текст");
    EXPECT_FALSE(plain.is_important());
    EXPECT_TRUE(plain.mark_read());
    EXPECT_FALSE(plain.mark_read());
    const Notification exclamation("Title", "Wow!");
    EXPECT_TRUE(exclamation.is_important());
}

TEST(AppSettingsTest, LanguageVolumeAndReset) {
    EXPECT_THROW(AppSettings("ru", -1, "light"), InvalidVolumeException);
    EXPECT_THROW(AppSettings("ru", 101, "light"), InvalidVolumeException);
    AppSettings settings("ru", 70, "light");
    EXPECT_FALSE(settings.change_language("ru"));
    EXPECT_FALSE(settings.change_language("de"));
    EXPECT_TRUE(settings.change_language("en"));
    EXPECT_FALSE(settings.change_language("en"));
    EXPECT_TRUE(settings.uses_theme("LIGHT"));
    EXPECT_FALSE(settings.uses_theme("dark"));
    EXPECT_TRUE(settings.set_default_volume(85));
    EXPECT_FALSE(settings.set_default_volume(85));
    EXPECT_THROW(settings.set_default_volume(-1), InvalidVolumeException);
    EXPECT_THROW(settings.set_default_volume(101), InvalidVolumeException);
    EXPECT_TRUE(settings.reset_to_defaults());
    EXPECT_FALSE(settings.reset_to_defaults());
    EXPECT_FALSE(AppSettings("ru", 70, "light").reset_to_defaults());
}

} // namespace
