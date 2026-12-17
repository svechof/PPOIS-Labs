#include "audio_collection/Album.h"
#include "audio_collection/Artist.h"
#include "audio_collection/AudioFile.h"
#include "audio_collection/AudioFormat.h"
#include "audio_collection/DuplicateFinder.h"
#include "audio_collection/Duration.h"
#include "audio_collection/ExportJob.h"
#include "audio_collection/FileScanner.h"
#include "audio_collection/Genre.h"
#include "audio_collection/ImportJob.h"
#include "audio_collection/Library.h"
#include "audio_collection/SearchQuery.h"
#include "audio_collection/StorageDevice.h"
#include "audio_collection/StorageFolder.h"
#include "audio_collection/Track.h"
#include "audio_collection/exceptions/ImportFailedException.h"

#include <cstddef>
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using audio_collection::Album;
using audio_collection::Artist;
using audio_collection::AudioFile;
using audio_collection::AudioFormat;
using audio_collection::DuplicateFinder;
using audio_collection::Duration;
using audio_collection::ExportJob;
using audio_collection::FileScanner;
using audio_collection::Genre;
using audio_collection::ImportFailedException;
using audio_collection::ImportJob;
using audio_collection::Library;
using audio_collection::SearchQuery;
using audio_collection::StorageDevice;
using audio_collection::StorageFolder;
using audio_collection::Track;

constexpr long long kMegabyte = 1024LL * 1024LL;

Genre make_genre() {
    return Genre("Rock", 80, "Guitar music");
}

AudioFormat make_lossless() {
    return AudioFormat("FLAC", 900, true);
}

AudioFormat make_lossy() {
    return AudioFormat("MP3", 320, false);
}

Track make_track(const std::string& title = "Night Drive") {
    return Track(title, Duration(3, 30), make_lossless(), make_genre());
}

TEST(AudioFileTest, SizeAndProperties) {
    const Track track = make_track();
    const Track other_track = make_track("Other");
    const AudioFile file("/music/night.flac", 2 * kMegabyte, track, make_lossless());
    const AudioFile small("/music/small.mp3", kMegabyte, other_track, make_lossy());
    EXPECT_TRUE(file.is_larger_than(small));
    EXPECT_FALSE(small.is_larger_than(file));
    EXPECT_TRUE(file.is_lossless());
    EXPECT_FALSE(small.is_lossless());
    EXPECT_TRUE(file.fits_into(2));
    EXPECT_FALSE(file.fits_into(1));
    EXPECT_FALSE(file.fits_into(0));
    EXPECT_TRUE(file.has_extension(".FLAC"));
    EXPECT_FALSE(file.has_extension(".mp3"));
    EXPECT_TRUE(file.belongs_to(track));
    EXPECT_FALSE(file.belongs_to(other_track));
    const AudioFile empty("/music/empty.flac", 0, track, make_lossless());
    EXPECT_TRUE(empty.fits_into(0));
    EXPECT_EQ(file.size_mb(), 2);
    EXPECT_EQ(empty.size_mb(), 0);
    EXPECT_THROW(AudioFile("/music/bad.flac", -1, track, make_lossless()), std::invalid_argument);
}

TEST(StorageFolderTest, SpaceAndReservation) {
    const Track track = make_track();
    const AudioFile file("/music/night.flac", 2 * kMegabyte, track, make_lossless());
    StorageFolder folder("/music", 3);
    EXPECT_EQ(folder.capacity_mb(), 3);
    EXPECT_EQ(folder.free_space_mb(), 3);
    EXPECT_TRUE(folder.can_store(file));
    EXPECT_FALSE(folder.reserve(0));
    EXPECT_FALSE(folder.reserve(-1));
    EXPECT_FALSE(folder.reserve(4));
    EXPECT_TRUE(folder.reserve(2));
    EXPECT_EQ(folder.free_space_mb(), 1);
    EXPECT_FALSE(folder.can_store(file));
    EXPECT_TRUE(folder.matches_path("/MUSIC"));
    EXPECT_FALSE(folder.matches_path("/video"));
}

TEST(StorageDeviceTest, FoldersAndFreeSpace) {
    StorageDevice device("SSD", 10);
    StorageFolder first("/music", 6);
    first.reserve(1);
    const StorageFolder second("/video", 5);
    const StorageFolder third("/backup", 4);
    EXPECT_TRUE(device.add_folder(first));
    EXPECT_FALSE(device.add_folder(second));
    EXPECT_TRUE(device.add_folder(third));
    EXPECT_EQ(device.total_free_mb(), 9);
    EXPECT_TRUE(device.named("ssd"));
    EXPECT_FALSE(device.named("hdd"));
}

TEST(LibraryTest, AlbumsAndTracks) {
    const Artist artist("The Band", 2001, "UK");
    Album album("Midnight", 2020, artist);
    const Track first = make_track("Night Drive");
    const Track second = Track("Dawn", Duration(2, 0), make_lossless(), make_genre());
    album.add_track(first);
    album.add_track(second);
    Library library("Home", 2022);
    EXPECT_EQ(library.album_count(), std::size_t{0});
    EXPECT_TRUE(library.add_album(album));
    EXPECT_FALSE(library.add_album(Album("Midnight", 2021, artist)));
    EXPECT_EQ(library.album_count(), std::size_t{1});
    EXPECT_EQ(library.total_tracks(), 2);
    const SearchQuery query("night", 0, "");
    EXPECT_EQ(library.count_matching(query), std::size_t{1});
    EXPECT_TRUE(library.library_named("home"));
    EXPECT_FALSE(library.library_named("work"));
    EXPECT_EQ(library.age(2026), 4);
    EXPECT_EQ(library.age(2000), 0);
}

TEST(ImportJobTest, SuccessRate) {
    ImportJob job("/imports");
    EXPECT_THROW((void)job.success_rate(), ImportFailedException);
    job.record_import(false);
    EXPECT_THROW((void)job.success_rate(), ImportFailedException);
    job.record_import(true);
    EXPECT_EQ(job.success_rate(), 50);
    job.record_import(true);
    EXPECT_EQ(job.success_rate(), 66);
    EXPECT_TRUE(job.matches_source("/IMPORTS"));
    EXPECT_FALSE(job.matches_source("/other"));
}

TEST(ExportJobTest, Progress) {
    ExportJob job("/export", 4);
    EXPECT_EQ(job.progress_percent(), 0);
    EXPECT_FALSE(job.export_more(0));
    EXPECT_FALSE(job.export_more(5));
    EXPECT_TRUE(job.export_more(2));
    EXPECT_EQ(job.progress_percent(), 50);
    EXPECT_TRUE(job.export_more(2));
    EXPECT_EQ(job.progress_percent(), 100);
    EXPECT_FALSE(job.export_more(1));
    EXPECT_TRUE(job.targets("/EXPORT"));
    EXPECT_FALSE(job.targets("/other"));
    const ExportJob empty("/export", 0);
    EXPECT_EQ(empty.progress_percent(), 0);
}

TEST(DuplicateFinderTest, SimilarityAndMatches) {
    const DuplicateFinder finder(0.5);
    EXPECT_DOUBLE_EQ(finder.similarity(0, 0), 0.0);
    EXPECT_DOUBLE_EQ(finder.similarity(0, 4), 0.0);
    EXPECT_DOUBLE_EQ(finder.similarity(5, 4), 1.0);
    EXPECT_DOUBLE_EQ(finder.similarity(2, 4), 0.5);
    EXPECT_DOUBLE_EQ(finder.match_share(), 0.0);
    DuplicateFinder tracker(0.5);
    EXPECT_TRUE(tracker.compare(3, 4));
    EXPECT_FALSE(tracker.compare(1, 4));
    EXPECT_DOUBLE_EQ(tracker.match_share(), 0.5);
}

TEST(FileScannerTest, ExtensionsAndRoot) {
    const std::vector<std::string> extensions = {".mp3", ".flac"};
    FileScanner scanner("/music", extensions);
    EXPECT_TRUE(scanner.is_supported("/music/a.MP3"));
    EXPECT_FALSE(scanner.is_supported("/music/a.wav"));
    EXPECT_TRUE(scanner.is_in_root("/music/sub/a.flac"));
    EXPECT_FALSE(scanner.is_in_root("/video/a.mp3"));
    EXPECT_FALSE(scanner.is_in_root("/music2/a.mp3"));
    EXPECT_TRUE(scanner.is_in_root("/music"));
    FileScanner slash_scanner("/music/", extensions);
    EXPECT_TRUE(slash_scanner.is_in_root("/music/a.mp3"));
    EXPECT_TRUE(scanner.register_file("/music/song.mp3"));
    EXPECT_FALSE(scanner.register_file("/music/song.wav"));
    EXPECT_FALSE(scanner.register_file("/other/song.mp3"));
}

} // namespace
