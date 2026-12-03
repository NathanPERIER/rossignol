
#pragma once

#include "rossignol/algorithm/check_pixels.hh"
#include "rossignol/algorithm/map_pixels.hh"


namespace rol::algo {

template <rol::colour_with_alpha Colour>
requires(std::same_as<rol::colour_channel_t<Colour>, uint8_t>)
rol::basic_image<rol::without_alpha_t<Colour>> has_transparency(const rol::basic_image<Colour>& img) {
    return check_any_pixel<rol::without_alpha_t<Colour>>(img, [](const Colour& pixel) {
        return rol::get_alpha(pixel) < 255;
    });
}

template <rol::colour_with_alpha Colour>
rol::basic_image<rol::without_alpha_t<Colour>> remove_alpha(const rol::basic_image<Colour>& img) {
    return map_pixels<rol::without_alpha_t<Colour>>(img, [](const Colour& pixel) {
        return rol::remove_alpha(pixel);
    });
}

template <rol::colour_alpha_capable Colour>
rol::basic_image<rol::with_alpha_t<Colour>> add_alpha(const rol::basic_image<Colour>& img) {
    return map_pixels<rol::with_alpha_t<Colour>>(img, [](const Colour& pixel) {
        return rol::add_alpha(pixel);
    });
}

} // namespace rol::algo
