#include "audio_collection/DuplicateFinder.h"

namespace audio_collection {

DuplicateFinder::DuplicateFinder(double similarity_threshold) : similarity_threshold_(similarity_threshold) {
}

double DuplicateFinder::similarity(int shared_words, int total_words) {
    if (total_words <= 0 || shared_words <= 0) {
        return 0.0;
    }
    const int bounded_shared = shared_words > total_words ? total_words : shared_words;
    return static_cast<double>(bounded_shared) / static_cast<double>(total_words);
}

bool DuplicateFinder::compare(int shared_words, int total_words) {
    ++compared_pairs_;
    const bool is_duplicate = similarity(shared_words, total_words) >= similarity_threshold_;
    if (is_duplicate) {
        ++matches_found_;
    }
    return is_duplicate;
}

double DuplicateFinder::match_share() const {
    if (compared_pairs_ <= 0) {
        return 0.0;
    }
    return static_cast<double>(matches_found_) / static_cast<double>(compared_pairs_);
}

} // namespace audio_collection
