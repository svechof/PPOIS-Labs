#include "audio_collection/AudioFormat.h"
#include "audio_collection/Bookmark.h"
#include "audio_collection/Duration.h"
#include "audio_collection/Equalizer.h"
#include "audio_collection/EqualizerPreset.h"
#include "audio_collection/Genre.h"
#include "audio_collection/PlayHistory.h"
#include "audio_collection/PlaybackQueue.h"
#include "audio_collection/PlaybackSession.h"
#include "audio_collection/Player.h"
#include "audio_collection/Playlist.h"
#include "audio_collection/PlaylistEntry.h"
#include "audio_collection/SmartPlaylist.h"
#include "audio_collection/Track.h"
#include "audio_collection/exceptions/EmptyQueueException.h"
#include "audio_collection/exceptions/InvalidBookmarkException.h"
#include "audio_collection/exceptions/InvalidPlaylistEntryException.h"
#include "audio_collection/exceptions/InvalidVolumeException.h"
#include "audio_collection/exceptions/TrackNotFoundException.h"

#include <gtest/gtest.h>
#include <string>

namespace {

using audio_collection::AudioFormat;
using audio_collection::Bookmark;
using audio_collection::Duration;
using audio_collection::EmptyQueueException;
using audio_collection::Equalizer;
using audio_collection::EqualizerPreset;
using audio_collection::Genre;
using audio_collection::InvalidBookmarkException;
using audio_collection::InvalidPlaylistEntryException;
using audio_collection::InvalidVolumeException;
using audio_collection::PlaybackQueue;
using audio_collection::PlaybackSession;
using audio_collection::Player;
using audio_collection::PlayHistory;
using audio_collection::Playlist;
using audio_collection::PlaylistEntry;
using audio_collection::SmartPlaylist;
using audio_collection::Track;
using audio_collection::TrackNotFoundException;

Track make_track(const std::string& title, int minutes) {
    const Genre genre("Rock", 80, "Guitar music");
    const AudioFormat format("FLAC", 900, true);
    return Track(title, Duration(minutes, 0), format, genre);
}

TEST(PlaylistEntryTest, PositionAndFavorite) {
    const Track try_one = make_track("Track A", 2);
    const Track try_two = make_track("Track B", 3);
    PlaylistEntry first(try_one, 1);
    const PlaylistEntry second(try_two, 2);
    EXPECT_THROW(PlaylistEntry(try_one, 0), InvalidPlaylistEntryException);
    EXPECT_EQ(first.duration_seconds(), 120);
    EXPECT_TRUE(first.is_before(second));
    EXPECT_FALSE(second.is_before(first));
    EXPECT_TRUE(first.is_at(1));
    EXPECT_FALSE(first.is_at(2));
    EXPECT_TRUE(first.shares_position_with(PlaylistEntry(try_two, 1)));
    EXPECT_FALSE(first.shares_position_with(second));
    EXPECT_TRUE(first.toggle_favorite());
    EXPECT_FALSE(first.toggle_favorite());
    EXPECT_TRUE(first.move_to(3));
    EXPECT_FALSE(first.move_to(3));
    EXPECT_THROW(first.move_to(0), InvalidPlaylistEntryException);
}

TEST(PlaylistTest, EntriesAndDuration) {
    const Track try_one = make_track("Track A", 2);
    const Track try_two = make_track("Track B", 3);
    Playlist playlist("Road", 2024);
    EXPECT_TRUE(playlist.add_entry(PlaylistEntry(try_one, 1)));
    EXPECT_TRUE(playlist.add_entry(PlaylistEntry(try_two, 2)));
    EXPECT_FALSE(playlist.add_entry(PlaylistEntry(try_two, 1)));
    EXPECT_EQ(playlist.total_seconds(), 300);
    const std::string info = playlist.playlist_info();
    EXPECT_NE(info.find("Road"), std::string::npos);
    EXPECT_NE(info.find("2024"), std::string::npos);
    EXPECT_NE(info.find("2"), std::string::npos);
}

TEST(SmartPlaylistTest, RuleMatching) {
    const SmartPlaylist smart("Favorites", 4, "Rock");
    EXPECT_TRUE(smart.accepts(5, "rock"));
    EXPECT_FALSE(smart.accepts(3, "Rock"));
    EXPECT_FALSE(smart.accepts(5, "Jazz"));
    EXPECT_NE(smart.describe_rule().find("Rock"), std::string::npos);
    const SmartPlaylist any("Any", 1, "");
    EXPECT_TRUE(any.accepts(1, "Jazz"));
    EXPECT_NE(any.describe_rule().find("любой"), std::string::npos);
}

TEST(PlaybackQueueTest, NextAndRepeat) {
    const Track try_one = make_track("Track A", 2);
    const Track try_two = make_track("Track B", 3);
    PlaybackQueue empty_queue(false);
    EXPECT_FALSE(empty_queue.has_next());
    EXPECT_THROW(empty_queue.next(), EmptyQueueException);
    PlaybackQueue queue(false);
    queue.enqueue(try_one);
    queue.enqueue(try_two);
    EXPECT_TRUE(queue.has_next());
    EXPECT_EQ(&queue.next(), &try_one);
    EXPECT_TRUE(queue.has_next());
    EXPECT_EQ(&queue.next(), &try_two);
    EXPECT_FALSE(queue.has_next());
    EXPECT_THROW(queue.next(), TrackNotFoundException);
    PlaybackQueue repeating(true);
    repeating.enqueue(try_one);
    repeating.enqueue(try_two);
    EXPECT_EQ(&repeating.next(), &try_one);
    EXPECT_EQ(&repeating.next(), &try_two);
    EXPECT_TRUE(repeating.has_next());
    EXPECT_EQ(&repeating.next(), &try_one);
}

TEST(PlayerTest, PlaybackAndVolume) {
    const Track try_one = make_track("Track A", 2);
    const Track try_two = make_track("Track B", 3);
    EXPECT_THROW(Player(-1), InvalidVolumeException);
    EXPECT_THROW(Player(101), InvalidVolumeException);
    Player player(70);
    EXPECT_THROW(player.start_playback(), EmptyQueueException);
    EXPECT_FALSE(player.skip_to_next());
    player.add_to_queue(try_one);
    player.add_to_queue(try_two);
    EXPECT_EQ(&player.start_playback(), &try_one);
    EXPECT_TRUE(player.skip_to_next());
    EXPECT_FALSE(player.skip_to_next());
    EXPECT_TRUE(player.set_volume(80));
    EXPECT_FALSE(player.set_volume(80));
    EXPECT_THROW(player.set_volume(101), InvalidVolumeException);
    EXPECT_THROW(player.set_volume(-1), InvalidVolumeException);
    const EqualizerPreset preset(4.0, "Bass", 1.0);
    EXPECT_NO_THROW(player.enable_equalizer(preset));
    EXPECT_NO_THROW(player.disable_equalizer());
}

TEST(PlaybackSessionTest, Statistics) {
    const Duration duration(2, 0);
    PlaybackSession morning(1079);
    EXPECT_FALSE(morning.starts_in_evening());
    EXPECT_DOUBLE_EQ(morning.average_track_seconds(), 0.0);
    morning.record_play(duration);
    EXPECT_DOUBLE_EQ(morning.average_track_seconds(), 120.0);
    PlaybackSession evening(1080);
    EXPECT_TRUE(evening.starts_in_evening());
    evening.record_play(Duration(4, 0));
    evening.record_play(Duration(2, 0));
    EXPECT_DOUBLE_EQ(evening.average_track_seconds(), 180.0);
}

TEST(PlayHistoryTest, LimitAndAverage) {
    const Duration duration(2, 0);
    PlayHistory history(2);
    EXPECT_FALSE(history.is_full());
    EXPECT_DOUBLE_EQ(history.average_play_seconds(), 0.0);
    EXPECT_TRUE(history.add_play(duration));
    EXPECT_TRUE(history.add_play(Duration(4, 0)));
    EXPECT_TRUE(history.is_full());
    EXPECT_FALSE(history.add_play(duration));
    EXPECT_DOUBLE_EQ(history.average_play_seconds(), 180.0);
}

TEST(EqualizerTest, PresetsAndGains) {
    Equalizer equalizer;
    EXPECT_NO_THROW(equalizer.apply_preset(EqualizerPreset(4.0, "Bass", 1.0)));
    EXPECT_NO_THROW(equalizer.reset());
    const EqualizerPreset flat(0.0, "Flat", 0.0);
    EXPECT_TRUE(flat.is_flat());
    EqualizerPreset bass(4.0, "Bass Boost", 1.0);
    EXPECT_FALSE(bass.is_flat());
    EXPECT_TRUE(bass.matches_name("bass boost"));
    EXPECT_FALSE(bass.matches_name("vocal"));
    EXPECT_DOUBLE_EQ(bass.boost_bass(20.0), 12.0);
    EXPECT_DOUBLE_EQ(bass.boost_bass(-50.0), -12.0);
}

TEST(BookmarkTest, PositionAndCaption) {
    EXPECT_THROW(Bookmark("bad", -1, "note"), InvalidBookmarkException);
    Bookmark bookmark("Chorus", 65, "Favorite part");
    const Bookmark near_bookmark("Other", 60, "");
    EXPECT_TRUE(bookmark.is_near(near_bookmark, 5));
    EXPECT_FALSE(bookmark.is_near(near_bookmark, 4));
    EXPECT_FALSE(bookmark.is_near(near_bookmark, -1));
    const Bookmark far_bookmark("Far", 10, "");
    EXPECT_TRUE(far_bookmark.is_near(Bookmark("High", 20, ""), 10));
    EXPECT_EQ(bookmark.caption(), "Chorus — Favorite part");
    EXPECT_EQ(Bookmark("Solo", 0, "").caption(), "Solo");
    EXPECT_TRUE(bookmark.update_position(70));
    EXPECT_FALSE(bookmark.update_position(70));
    EXPECT_THROW(bookmark.update_position(-5), InvalidBookmarkException);
}

} // namespace
