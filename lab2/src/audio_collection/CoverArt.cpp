#include "audio_collection/CoverArt.h"

#include "audio_collection/detail/text_utils.h"

#include <string>
#include <utility>

namespace audio_collection {
namespace {

constexpr int kHighResolutionSidePx = 1000;

} // namespace

CoverArt::CoverArt(int width_px, std::string file_path, int height_px)
    : file_path_(std::move(file_path)), width_px_(width_px), height_px_(height_px) {
}

bool CoverArt::is_square() const {
    return width_px_ == height_px_;
}

bool CoverArt::is_high_resolution() const {
    return (width_px_ >= kHighResolutionSidePx) && (height_px_ >= kHighResolutionSidePx);
}

bool CoverArt::is_supported_image() const {
    const bool png = detail::ends_with_ignore_case(file_path_, ".png");
    const bool jpg = detail::ends_with_ignore_case(file_path_, ".jpg");
    const bool jpeg = detail::ends_with_ignore_case(file_path_, ".jpeg");
    return png || jpg || jpeg;
}

} // namespace audio_collection
