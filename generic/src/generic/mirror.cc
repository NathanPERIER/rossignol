#include "rossignol/generic/mirror.hh"

#include "rossignol/algorithm/mirror.hh"
#include "rossignol/utils/errors/check.hh"


namespace rol::generic {

template <typename Colour>
basic_image<Colour> mirror::operator()(basic_image<Colour>& img) const {
    basic_image<Colour> res = img.share();
    switch(_direction) {
        case mirror_direction::horizontal: rol::algo::horizontal_mirror_inplace(res); break;
        case mirror_direction::vertical:   rol::algo::vertical_mirror_inplace(res);   break;
        default: throw rol::input_error("Unsupported mirror direction");
    }
    return res;
}

template <typename Colour>
basic_image<Colour> mirror::operator()(const basic_image<Colour>& img) const {
    switch(_direction) {
        case mirror_direction::horizontal: return rol::algo::horizontal_mirror(img);
        case mirror_direction::vertical:   return rol::algo::vertical_mirror(img);
        default: throw rol::input_error("Unsupported mirror direction");
    }
}

image mirror::operator()(image& img) const {
    const auto visitor = [this]<typename Colour>(basic_image<Colour>& img) -> image {
        return operator()(img);
    };
    return std::visit(visitor, img);
}

image mirror::operator()(const image& img) const {
    const auto visitor = [this]<typename Colour>(const basic_image<Colour>& img) -> image {
        return operator()(img);
    };
    return std::visit(visitor, img);
}

} // namespace rol::generic
