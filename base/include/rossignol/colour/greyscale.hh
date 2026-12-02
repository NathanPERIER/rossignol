
#pragma once

#include <cstdint>

#include "rossignol/colour/colour_traits.hh"


namespace rol {

struct greyscale {
    uint8_t grey;

    bool operator==(const greyscale& col) const = default;
};

struct greyscalea {
    uint8_t grey;
    uint8_t a = 255;

    bool operator==(const greyscalea& col) const = default;
};


template <>
struct colour_traits<rol::greyscale> {
    using channel_type = uint8_t;
    static constexpr bool has_alpha = false;
    using with_alpha = rol::greyscalea;
    static constexpr with_alpha add_alpha(const rol::greyscale& col, const channel_type& value = 255) {
        return rol::greyscalea{ .grey = col.grey, .a = value };
    }
};

template <>
struct colour_traits<rol::greyscalea> {
    using channel_type = uint8_t;
    static constexpr bool has_alpha = true;
    static constexpr channel_type get_alpha(const rol::greyscalea& col) {
        return col.a;
    }
    static constexpr void set_alpha(rol::greyscalea& col, const channel_type& value) {
        col.a = value;
    }
    static constexpr rol::greyscalea transparent = rol::greyscalea { .grey = 0, .a = 0 };
    using without_alpha = rol::greyscale;
    static constexpr without_alpha remove_alpha(const rol::greyscalea& col) {
        return rol::greyscale{ .grey = col.grey };
    }
};

} // namespace rol
