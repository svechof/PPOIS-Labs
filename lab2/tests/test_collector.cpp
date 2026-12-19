#include "audio_collection/Album.h"
#include "audio_collection/Artist.h"
#include "audio_collection/AudioFormat.h"
#include "audio_collection/Collector.h"
#include "audio_collection/Duration.h"
#include "audio_collection/Genre.h"
#include "audio_collection/Library.h"
#include "audio_collection/ListeningStats.h"
#include "audio_collection/Purchase.h"
#include "audio_collection/Recommendation.h"
#include "audio_collection/RecommendationEngine.h"
#include "audio_collection/Review.h"
#include "audio_collection/Store.h"
#include "audio_collection/Subscription.h"
#include "audio_collection/Track.h"
#include "audio_collection/Wishlist.h"
#include "audio_collection/WishlistItem.h"
#include "audio_collection/exceptions/PurchaseFailedException.h"
#include "audio_collection/exceptions/SubscriptionExpiredException.h"

#include <cstddef>
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

namespace {

using audio_collection::Album;
using audio_collection::Artist;
using audio_collection::AudioFormat;
using audio_collection::Collector;
using audio_collection::Duration;
using audio_collection::Genre;
using audio_collection::Library;
using audio_collection::ListeningStats;
using audio_collection::Purchase;
using audio_collection::PurchaseFailedException;
using audio_collection::Recommendation;
using audio_collection::RecommendationEngine;
using audio_collection::Review;
using audio_collection::Store;
using audio_collection::Subscription;
using audio_collection::SubscriptionExpiredException;
using audio_collection::Track;
using audio_collection::Wishlist;
using audio_collection::WishlistItem;

Album make_album(const std::string& title = "Midnight") {
    const Artist artist("The Band", 2001, "UK");
    return Album(title, 2020, artist);
}

std::string repeat_word(const std::string& word, int times) {
    std::string text;
    for (int index = 0; index < times; ++index) {
        text += word + " ";
    }
    return text;
}

TEST(CollectorTest, EmailAndLibrary) {
    Library library("Home", 2022);
    library.add_album(make_album());
    Collector collector("Alex", library, "alex@example.com");
    EXPECT_EQ(collector.count_albums(), std::size_t{1});
    EXPECT_EQ(collector.contact_line(), "Alex <alex@example.com>");
    EXPECT_FALSE(collector.change_email("bad"));
    EXPECT_FALSE(collector.change_email("@bad.com"));
    EXPECT_FALSE(collector.change_email("bad@"));
    EXPECT_FALSE(collector.change_email("alex@example.com"));
    EXPECT_TRUE(collector.change_email("new@example.com"));
    EXPECT_EQ(collector.contact_line(), "Alex <new@example.com>");
}

TEST(WishlistItemTest, PriceAndPriority) {
    WishlistItem item(1200, "Midnight", 2);
    EXPECT_TRUE(item.is_urgent());
    EXPECT_EQ(item.current_price(), 1200);
    EXPECT_TRUE(item.is_for_album("midnight"));
    EXPECT_FALSE(item.is_for_album("Day"));
    EXPECT_FALSE(item.apply_discount(0));
    EXPECT_FALSE(item.apply_discount(100));
    EXPECT_TRUE(item.apply_discount(10));
    EXPECT_EQ(item.current_price(), 1080);
    EXPECT_TRUE(item.same_album_as(WishlistItem(500, "MIDNIGHT", 4)));
    EXPECT_FALSE(WishlistItem(500, "Day", 4).is_urgent());
    EXPECT_FALSE(item.same_album_as(WishlistItem(500, "Day", 1)));
}

TEST(WishlistTest, ItemsAndTotal) {
    Wishlist wishlist("Alex", 2024);
    EXPECT_TRUE(wishlist.add_item(WishlistItem(1000, "Midnight", 1)));
    EXPECT_FALSE(wishlist.add_item(WishlistItem(900, "midnight", 2)));
    EXPECT_TRUE(wishlist.add_item(WishlistItem(500, "Day", 3)));
    EXPECT_EQ(wishlist.total_price(), 1500);
    const std::string info = wishlist.wishlist_info();
    EXPECT_NE(info.find("Alex"), std::string::npos);
    EXPECT_NE(info.find("2"), std::string::npos);
}

TEST(StoreTest, CatalogAndTrust) {
    Store store("MusicHub", 4.5, "RU");
    const Album album = make_album();
    EXPECT_TRUE(store.add_album(album));
    EXPECT_FALSE(store.add_album(make_album()));
    EXPECT_NE(store.find_album("midnight"), nullptr);
    EXPECT_EQ(store.find_album("unknown"), nullptr);
    EXPECT_TRUE(store.trusted_in("ru"));
    EXPECT_FALSE(store.trusted_in("US"));
    EXPECT_FALSE(Store("Low", 3.5, "RU").trusted_in("RU"));
    EXPECT_TRUE(store.matches_name("musichub"));
    EXPECT_FALSE(store.matches_name("other"));
}

TEST(PurchaseTest, PriceAndRefund) {
    Store store("MusicHub", 4.5, "RU");
    Store other_store("Other", 4.0, "RU");
    const Album album = make_album();
    const Album other_album = make_album("Day");
    const Purchase purchase(store, album, 1600);
    EXPECT_TRUE(purchase.is_expensive());
    EXPECT_FALSE(Purchase(store, album, 1200).is_expensive());
    EXPECT_EQ(purchase.refund_amount(50), 800);
    EXPECT_EQ(purchase.refund_amount(0), 0);
    EXPECT_EQ(purchase.refund_amount(101), 0);
    EXPECT_TRUE(purchase.is_purchase_of(store, album));
    EXPECT_FALSE(purchase.is_purchase_of(other_store, album));
    EXPECT_FALSE(purchase.is_purchase_of(store, other_album));
    EXPECT_THROW(Purchase(store, album, -1), PurchaseFailedException);
}

TEST(SubscriptionTest, PaymentsAndRenewal) {
    Subscription subscription(300, "Pro", 3);
    EXPECT_EQ(subscription.total_paid(), 900);
    EXPECT_TRUE(subscription.is_plan("pro"));
    EXPECT_FALSE(subscription.is_plan("free"));
    EXPECT_FALSE(subscription.renew(0));
    EXPECT_FALSE(subscription.renew(-1));
    EXPECT_TRUE(subscription.renew(2));
    EXPECT_EQ(subscription.total_paid(), 1500);
    EXPECT_THROW(Subscription(-1, "Pro", 1), std::invalid_argument);
    EXPECT_THROW(Subscription(300, "Pro", -1), std::invalid_argument);
    const Subscription expired(300, "Pro", 0);
    EXPECT_THROW((void)expired.total_paid(), SubscriptionExpiredException);
}

TEST(ReviewTest, LengthAndOwnership) {
    const Album album = make_album();
    const Album other_album = make_album("Day");
    const Review short_review("Alex", album, "Great album!");
    EXPECT_EQ(short_review.word_count(), 2);
    EXPECT_FALSE(short_review.is_long());
    EXPECT_TRUE(short_review.is_review_of(album, "alex"));
    EXPECT_FALSE(short_review.is_review_of(other_album, "Alex"));
    EXPECT_FALSE(short_review.is_review_of(album, "Sam"));
    const Review long_review("Alex", album, repeat_word("word", 30));
    EXPECT_TRUE(long_review.is_long());
    EXPECT_FALSE(Review("Alex", album, repeat_word("word", 29)).is_long());
}

TEST(ListeningStatsTest, MinutesAndFavorite) {
    ListeningStats stats("Rock");
    EXPECT_FALSE(stats.record_listening(0));
    EXPECT_FALSE(stats.record_listening(-5));
    EXPECT_DOUBLE_EQ(stats.average_minutes_per_play(), 0.0);
    EXPECT_TRUE(stats.record_listening(90));
    EXPECT_TRUE(stats.record_listening(30));
    EXPECT_DOUBLE_EQ(stats.average_minutes_per_play(), 60.0);
    EXPECT_TRUE(stats.favorite_is("rock"));
    EXPECT_FALSE(stats.favorite_is("jazz"));
}

TEST(RecommendationTest, ScoreAndReason) {
    Recommendation recommendation("Midnight", 0.8, "Genre match");
    EXPECT_TRUE(recommendation.is_strong());
    EXPECT_FALSE(Recommendation("Midnight", 0.6, "Low").is_strong());
    EXPECT_FALSE(recommendation.raise_score(0.0));
    EXPECT_FALSE(recommendation.raise_score(-0.5));
    EXPECT_TRUE(recommendation.raise_score(0.5));
    EXPECT_FALSE(recommendation.raise_score(0.5));
    const std::string explanation = recommendation.explanation();
    EXPECT_NE(explanation.find("Midnight"), std::string::npos);
    EXPECT_NE(explanation.find("Genre match"), std::string::npos);
}

TEST(RecommendationEngineTest, LimitsAndHistory) {
    RecommendationEngine engine(0.7);
    EXPECT_TRUE(engine.passes(0.8));
    EXPECT_TRUE(engine.passes(0.7));
    EXPECT_FALSE(engine.passes(0.6));
    EXPECT_FALSE(engine.history_enabled());
    EXPECT_EQ(engine.limit_results(0), 0);
    EXPECT_EQ(engine.limit_results(-1), 0);
    EXPECT_EQ(engine.limit_results(3), 3);
    EXPECT_EQ(engine.limit_results(10), 5);
    engine.set_max_results(0);
    EXPECT_EQ(engine.limit_results(10), 5);
    engine.set_max_results(3);
    EXPECT_EQ(engine.limit_results(10), 3);
    engine.enable_history();
    EXPECT_TRUE(engine.history_enabled());
}

} // namespace
