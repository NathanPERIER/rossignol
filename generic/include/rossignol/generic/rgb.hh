
#pragma once

#include "rossignol/image/generic.hh"


namespace rol::generic {

class to_rgb {
public:
    /// @brief included for convenience, simply shares the input image
    rgb_image operator()(rgb_image& img) const { return img.share(); }
    /// @brief included for convenience, simply copies the input image
    rgb_image operator()(const rgb_image& img) const { return img.clone(); }
    rgb_image operator()(const greyscale_image& img) const;
    rgb_image operator()(const binary_image& img) const;
    rgb_image operator()(const layer& img) const;
    rgb_image operator()(const coefficient_plane& img) const;

    rgb_image operator()(image& img) const;
    rgb_image operator()(const image& img) const;
};

} // namespace rol::generic
