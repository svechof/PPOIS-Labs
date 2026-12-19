#include "audio_collection/VolumeNormalizer.h"

#include <cmath>
#include <stdexcept>

namespace audio_collection {
namespace {

constexpr double kDecibelsFactor = 20.0;

} // namespace

VolumeNormalizer::VolumeNormalizer(double target_level) : target_level_(target_level) {
    if (!std::isfinite(target_level_) || target_level_ <= 0.0) {
        throw std::invalid_argument("Целевой уровень громкости должен быть положительным и конечным");
    }
}

bool VolumeNormalizer::needs_normalization(double peak_level) const {
    return peak_level > target_level_;
}

double VolumeNormalizer::gain_for(double peak_level) {
    if (!needs_normalization(peak_level) || peak_level <= 0.0) {
        return 0.0;
    }
    ++processed_count_;
    return kDecibelsFactor * std::log10(target_level_ / peak_level);
}

int VolumeNormalizer::processed_files() const {
    return processed_count_;
}

} // namespace audio_collection
