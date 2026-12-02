
#pragma once

#include "rossignol/image/basic_image.hh"


namespace rol::algo {

template <typename Colour>
void vertical_mirror_inplace(basic_image<Colour>& img) {
    img.invert_y();
}

template <typename Colour>
basic_image<Colour> vertical_mirror(const basic_image<Colour>& img) {
    basic_image<Colour> res = img.clone();
    vertical_mirror_inplace(res);
    return res;
}

template <typename Colour>
void horizontal_mirror_inplace(basic_image<Colour>& img) {
    for(std::size_t y = 0; y < img.height(); y++) {
        std::span<Colour> row = img[y];
        std::reverse(row.begin(), row.end());
    }
}

template <typename Colour>
basic_image<Colour> horizontal_mirror(const basic_image<Colour>& img) {
    basic_image<Colour> res(img.size());
    for(std::size_t y = 0; y < img.height(); y++) {
        std::copy(img[y].rbegin(), img[y].rend(), res[y].begin());
    }
    return res;
}

} // namespace rol::algo
