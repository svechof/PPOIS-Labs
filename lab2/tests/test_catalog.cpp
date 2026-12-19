#include "audio_collection/Album.h"
#include "audio_collection/Artist.h"
#include "audio_collection/AudioFormat.h"
#include "audio_collection/CoverArt.h"
#include "audio_collection/Credit.h"
#include "audio_collection/Duration.h"
#include "audio_collection/Genre.h"
#include "audio_collection/Label.h"
#include "audio_collection/Lyrics.h"
#include "audio_collection/Rating.h"
#include "audio_collection/SearchQuery.h"
#include "audio_collection/Tag.h"
#include "audio_collection/Track.h"
#include "audio_collection/exceptions/AudioCollectionException.h"
#include "audio_collection/exceptions/DuplicateTrackException.h"
#include "audio_collection/exceptions/InvalidBitrateException.h"
#include "audio_collection/exceptions/InvalidDurationException.h"
#include "audio_collection/exceptions/InvalidRatingException.h"

#include <cstddef>
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

namespace {

using audio_collection::Album;
using audio_collection::Artist;
using audio_collection::AudioCollectionException;
using audio_collection::AudioFormat;
using audio_collection::CoverArt;
using audio_collection::Credit;
using audio_collection::DuplicateTrackException;
using audio_collection::Duration;
using audio_collection::Genre;
using audio_collection::InvalidBitrateException;
using audio_collection::InvalidDurationException;
using audio_collection::InvalidRatingException;
using audio_collection::Label;
using audio_collection::Lyrics;
using audio_collection::Rating;
using audio_collection::SearchQuery;
using audio_collection::Tag;
using audio_collection::Track;

Genre make_rock() {
    return Genre("Rock", 80, "Guitar music");
}

AudioFormat make_flac() {
    return AudioFormat("FLAC", 900, true);
}

Duration make_duration() {
    return Duration(3, 30);
}

Track make_track(const std::string& title = "Night Drive") {
    return Track(title, make_duration(), make_flac(), make_rock());
}

TEST(ArtistTest, CareerAndProfile) {
    const Artist artist("The Band", 2001, "UK");
    EXPECT_EQ(artist.career_years(2026), 25);
    EXPECT_EQ(artist.career_years(2000), 0);
    EXPECT_TRUE(artist.is_from_country("uk"));
    EXPECT_FALSE(artist.is_from_country("USA"));
    EXPECT_NE(artist.profile(2026).find("The Band (UK)"), std::string::npos);
    EXPECT_NE(artist.profile(2026).find("25"), std::string::npos);
}

TEST(GenreTest, MatchingAndDescription) {
    const Genre genre = make_rock();
    EXPECT_TRUE(genre.matches_name("rock"));
    EXPECT_FALSE(genre.matches_name("jazz"));
    const std::string description = genre.describe();
    EXPECT_NE(description.find("Rock"), std::string::npos);
    EXPECT_NE(description.find("80%"), std::string::npos);
}

TEST(DurationTest, ArithmeticAndValidation) {
    const Duration first(1, 40);
    const Duration second(0, 30);
    EXPECT_EQ(first.total_seconds(), 100);
    const Duration sum = first.plus(second);
    EXPECT_EQ(sum.total_seconds(), 130);
    EXPECT_EQ(sum.plus(Duration(1, 0)).total_seconds(), 190);
    EXPECT_THROW(Duration(-1, 0), InvalidDurationException);
    EXPECT_THROW(Duration(0, 60), InvalidDurationException);
    EXPECT_THROW(Duration(0, -1), InvalidDurationException);
    EXPECT_THROW(Duration(0, 60), AudioCollectionException);
    EXPECT_FALSE(std::string(AudioCollectionException("message").what()).empty());
}

TEST(AudioFormatTest, SizeAndSummary) {
    const Duration minute(1, 0);
    const AudioFormat flac = make_flac();
    EXPECT_TRUE(flac.is_lossless());
    EXPECT_EQ(flac.size_kb_for(minute), 6592);
    EXPECT_NE(flac.summary().find("lossless"), std::string::npos);
    EXPECT_NE(flac.summary().find("high quality"), std::string::npos);
    const AudioFormat mp3("MP3", 128, false);
    EXPECT_FALSE(mp3.is_lossless());
    EXPECT_NE(mp3.summary().find("standard quality"), std::string::npos);
    EXPECT_THROW(AudioFormat("BAD", 0, false), InvalidBitrateException);
    EXPECT_THROW(AudioFormat("BAD", -10, false), InvalidBitrateException);
}

TEST(LabelTest, AgeAndTitle) {
    const Label label("Blue Note", 1965, "US");
    EXPECT_EQ(label.age(2026), 61);
    EXPECT_EQ(label.age(1960), 0);
    EXPECT_EQ(label.display_title(), "Blue Note (US)");
}

TEST(TrackTest, PropertiesAndEdits) {
    Track track = make_track();
    EXPECT_EQ(track.duration_seconds(), 210);
    EXPECT_GT(track.estimated_size_kb(), 0);
    EXPECT_TRUE(track.is_longer_than(Duration(3, 0)));
    EXPECT_FALSE(track.is_longer_than(Duration(4, 0)));
    const SearchQuery empty("", 0, "");
    EXPECT_TRUE(track.matches_query(empty));
    EXPECT_TRUE(track.rename("New Title"));
    EXPECT_FALSE(track.rename("New Title"));
    EXPECT_FALSE(track.rename(""));
    EXPECT_TRUE(track.change_genre(Genre("Jazz", 50, "Improv")));
    EXPECT_FALSE(track.change_genre(Genre("Jazz", 50, "Improv")));
}

TEST(GenreTest, PopularityMustBePercent) {
    EXPECT_THROW(Genre("Rock", -1, "Guitar"), std::invalid_argument);
    EXPECT_THROW(Genre("Rock", 101, "Guitar"), std::invalid_argument);
}

TEST(AlbumTest, TracksAndSearch) {
    Artist artist("The Band", 2001, "UK");
    Album album("Midnight", 2020, artist);
    EXPECT_EQ(album.track_count(), std::size_t{0});
    const Track first = make_track("Night Drive");
    const Track second = Track("Dawn", Duration(2, 0), make_flac(), make_rock());
    album.add_track(first);
    album.add_track(second);
    EXPECT_THROW(album.add_track(first), DuplicateTrackException);
    EXPECT_EQ(album.track_count(), std::size_t{2});
    EXPECT_EQ(album.total_duration(), 330);
    const SearchQuery query("night", 0, "Rock");
    EXPECT_EQ(album.count_matching(query), std::size_t{1});
    EXPECT_TRUE(album.matches_title("midnight"));
    EXPECT_FALSE(album.matches_title("other"));
    EXPECT_TRUE(album.same_title_as(Album("Midnight", 2021, artist)));
    EXPECT_FALSE(album.same_title_as(Album("Day", 2020, artist)));
    EXPECT_NE(album.album_info(2026).find("2020"), std::string::npos);
}

TEST(RatingTest, ValidationAndComparison) {
    const Track track = make_track();
    Rating rating(track, 4, "Good");
    EXPECT_TRUE(rating.is_positive());
    EXPECT_TRUE(rating.has_comment());
    EXPECT_FALSE(rating.change_stars(0));
    EXPECT_TRUE(rating.change_stars(1));
    EXPECT_THROW(rating.change_stars(5), InvalidRatingException);
    const Rating lower(track, 2, "");
    EXPECT_TRUE(rating.is_higher_than(lower));
    const Track other_track = make_track("Other");
    const Rating other(other_track, 5, "");
    EXPECT_FALSE(rating.is_higher_than(other));
    EXPECT_FALSE(other.has_comment());
    EXPECT_THROW(Rating(track, 6, "Bad"), InvalidRatingException);
    EXPECT_THROW(Rating(track, 0, "Bad"), InvalidRatingException);
}

TEST(LyricsTest, WordsAndDuration) {
    const Track track("Short", Duration(1, 0), make_flac(), make_rock());
    const Lyrics lyrics("Hello rock world", track, "English");
    EXPECT_EQ(lyrics.word_count(), 3);
    EXPECT_TRUE(lyrics.contains_word("ROCK"));
    EXPECT_FALSE(lyrics.contains_word("pop"));
    EXPECT_FALSE(lyrics.contains_word(""));
    EXPECT_TRUE(lyrics.fits_track_duration());
    EXPECT_TRUE(lyrics.is_in_language("english"));
    EXPECT_FALSE(lyrics.is_in_language("russian"));
    std::string long_text;
    for (int index = 0; index < 61; ++index) {
        long_text += "word ";
    }
    const Lyrics long_lyrics(long_text, track, "English");
    EXPECT_FALSE(long_lyrics.fits_track_duration());
}

TEST(CreditTest, RoyaltyAndRole) {
    const Credit performer("Alex", 20, "Performer");
    EXPECT_TRUE(performer.is_performer());
    EXPECT_TRUE(Credit("Ivan", 10, "исполнитель").is_performer());
    EXPECT_FALSE(Credit("Sam", 10, "producer").is_performer());
    EXPECT_THROW(Credit("Sam", -5, "producer"), std::invalid_argument);
    EXPECT_THROW(Credit("Sam", 101, "producer"), std::invalid_argument);
    EXPECT_DOUBLE_EQ(performer.royalty_for(1000.0), 200.0);
    EXPECT_DOUBLE_EQ(performer.royalty_for(0.0), 0.0);
    EXPECT_DOUBLE_EQ(performer.royalty_for(-5.0), 0.0);
    EXPECT_EQ(performer.credit_line(), "Alex (Performer)");
}

TEST(CoverArtTest, GeometryAndFormat) {
    const CoverArt square(1200, "cover.PNG", 1200);
    EXPECT_TRUE(square.is_square());
    EXPECT_TRUE(square.is_high_resolution());
    EXPECT_TRUE(square.is_supported_image());
    const CoverArt small(400, "cover.jpg", 600);
    EXPECT_FALSE(small.is_square());
    EXPECT_FALSE(small.is_high_resolution());
    EXPECT_TRUE(small.is_supported_image());
    EXPECT_TRUE(CoverArt(100, "cover.jpeg", 100).is_supported_image());
    EXPECT_FALSE(CoverArt(100, "cover.bmp", 100).is_supported_image());
}

TEST(TagTest, UsageAndSummary) {
    Tag tag("Rock", "Guitar music");
    EXPECT_FALSE(tag.recognizes("jazz"));
    EXPECT_TRUE(tag.recognizes("rock"));
    EXPECT_NE(tag.summary().find("1"), std::string::npos);
    EXPECT_NE(tag.summary().find("Rock"), std::string::npos);
}

} // namespace
