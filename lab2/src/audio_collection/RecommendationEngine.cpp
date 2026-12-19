#include "audio_collection/RecommendationEngine.h"

namespace audio_collection {

RecommendationEngine::RecommendationEngine(double min_score) : min_score_(min_score) {
}

bool RecommendationEngine::passes(double score) const {
    return score >= min_score_;
}

int RecommendationEngine::limit_results(int requested) const {
    if (requested <= 0) {
        return 0;
    }
    return requested > max_results_ ? max_results_ : requested;
}

void RecommendationEngine::set_max_results(int max_results) {
    if (max_results > 0) {
        max_results_ = max_results;
    }
}

void RecommendationEngine::enable_history() {
    uses_history_ = true;
}

bool RecommendationEngine::history_enabled() const {
    return uses_history_;
}

} // namespace audio_collection
