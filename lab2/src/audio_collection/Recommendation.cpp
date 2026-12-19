#include "audio_collection/Recommendation.h"

#include <algorithm>
#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr double kStrongScore = 0.7;
constexpr double kMaxScore = 1.0;

} // namespace

Recommendation::Recommendation(std::string title, double score, std::string reason)
    : title_(std::move(title)), reason_(std::move(reason)), score_(score) {
}

bool Recommendation::is_strong() const {
    return score_ >= kStrongScore;
}

bool Recommendation::raise_score(double delta) {
    if (delta <= 0.0 || score_ >= kMaxScore) {
        return false;
    }
    const double updated = std::min(kMaxScore, score_ + delta);
    if (updated == score_) {
        return false;
    }
    score_ = updated;
    return true;
}

std::string Recommendation::explanation() const {
    return title_ + " — " + reason_;
}

} // namespace audio_collection
