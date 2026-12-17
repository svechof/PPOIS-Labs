#include "audio_collection/Equalizer.h"

#include "audio_collection/EqualizerPreset.h"

namespace audio_collection {
namespace {

constexpr double kFlatGain = 0.0;

} // namespace

Equalizer::Equalizer() : preset_(kFlatGain, "Flat", kFlatGain) {
}

void Equalizer::apply_preset(const EqualizerPreset& preset) {
    preset_ = preset;
    enabled_ = true;
}

void Equalizer::reset() {
    preset_ = EqualizerPreset(kFlatGain, "Flat", kFlatGain);
    enabled_ = false;
}

} // namespace audio_collection
