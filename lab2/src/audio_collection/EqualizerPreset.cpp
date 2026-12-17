#include "audio_collection/EqualizerPreset.h"

#include "audio_collection/detail/text_utils.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr double kFlatEpsilon = 0.001;
constexpr double kMaxGainDb = 12.0;

} // namespace

EqualizerPreset::EqualizerPreset(double bass_gain, std::string name, double treble_gain)
    : name_(std::move(name)), bass_gain_(bass_gain), treble_gain_(treble_gain) {
}

bool EqualizerPreset::is_flat() const {
    return std::abs(bass_gain_) < kFlatEpsilon && std::abs(treble_gain_) < kFlatEpsilon;
}

double EqualizerPreset::boost_bass(double delta) {
    const double raised = bass_gain_ + delta;
    bass_gain_ = std::max(-kMaxGainDb, std::min(kMaxGainDb, raised));
    return bass_gain_;
}

bool EqualizerPreset::matches_name(const std::string& name) const {
    return detail::equals_ignore_case(name_, name);
}

} // namespace audio_collection
