
#pragma once

#include "rossignol/image/generic.hh"
#include "rossignol/params/generic/greyscale_method.hh"


namespace rol::generic {

class to_greyscale {
public:
    to_greyscale(greyscale_method method = defaults::greyscale_method ): _method(method) {}

    greyscale_image operator()(const rgb_image& img) const;
    /// @brief included for convenience, simply shares the input image
    greyscale_image operator()(greyscale_image& img) const { return img.share(); }
    /// @brief included for convenience, simply copies the input image
    greyscale_image operator()(const greyscale_image& img) const { return img.clone(); }
    greyscale_image operator()(const binary_image& img) const;
    greyscale_image operator()(const layer& img) const;
    greyscale_image operator()(const coefficient_plane& img) const;

    greyscale_image operator()(image& img) const;
    greyscale_image operator()(const image& img) const;

private:
    greyscale_method _method;
};

} // namespace rol::generic
