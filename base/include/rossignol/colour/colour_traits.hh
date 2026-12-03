
#pragma once

#include <concepts>


namespace rol {

template <typename Colour>
struct colour_traits;

template <typename Colour>
concept registered_colour = (std::integral<typename colour_traits<Colour>::channel_type> || std::floating_point<typename colour_traits<Colour>::channel_type>) && requires() {
    { colour_traits<Colour>::has_alpha } -> std::same_as<bool>;
};

} // namespace rol


namespace rol::detail {

template <typename Colour>
concept colour_with_alpha_base = rol::registered_colour<Colour> && rol::colour_traits<Colour>::has_alpha && rol::registered_colour<typename rol::colour_traits<Colour>::without_alpha> && requires(Colour& col_ref, const Colour& col_cref, const rol::colour_traits<Colour>::channel_type& channel_value) {
    { rol::colour_traits<Colour>::transparent } -> std::same_as<Colour>;
    { rol::colour_traits<Colour>::get_alpha(col_ref) } -> std::same_as<typename rol::colour_traits<Colour>::channel_type>;
    { rol::colour_traits<Colour>::set_alpha(col_ref, channel_value) } -> std::same_as<void>;
    { rol::colour_traits<Colour>::remove_alpha(col_cref) } -> std::same_as<typename rol::colour_traits<Colour>::without_alpha>;
};

template <typename Colour>
concept colour_alpha_capable_base = rol::registered_colour<Colour> && !rol::colour_traits<Colour>::has_alpha && rol::registered_colour<typename rol::colour_traits<Colour>::with_alpha> && requires(const Colour& col_cref, const rol::colour_traits<Colour>::channel_type& channel_value) {
    { rol::colour_traits<Colour>::add_alpha(col_cref) } -> std::same_as<typename rol::colour_traits<Colour>::with_alpha>;
    { rol::colour_traits<Colour>::add_alpha(col_cref, channel_value) } -> std::same_as<typename rol::colour_traits<Colour>::with_alpha>;
};

} // namespace rol::detail


namespace rol {

template <registered_colour Colour>
using colour_channel_t = typename colour_traits<Colour>::channel_type;


template <typename Colour>
concept colour_with_alpha = detail::colour_with_alpha_base<Colour> && detail::colour_alpha_capable_base<typename colour_traits<Colour>::without_alpha> && std::same_as<Colour, typename colour_traits<typename colour_traits<Colour>::without_alpha>::with_alpha>;

template <typename Colour>
concept colour_alpha_capable = detail::colour_alpha_capable_base<Colour> && detail::colour_with_alpha_base<typename colour_traits<Colour>::with_alpha> && std::same_as<Colour, typename colour_traits<typename colour_traits<Colour>::with_alpha>::without_alpha>;


template <colour_with_alpha Colour>
using without_alpha_t = typename colour_traits<Colour>::without_alpha;

template <colour_alpha_capable Colour>
using with_alpha_t = typename colour_traits<Colour>::with_alpha;


template <colour_with_alpha Colour>
constexpr const Colour& transparent() {
    return colour_traits<Colour>::transparent;
}

template <colour_with_alpha Colour>
constexpr colour_channel_t<Colour> get_alpha(const Colour& col) {
    return colour_traits<Colour>::get_alpha(col);
}

template <colour_with_alpha Colour>
requires(std::integral<colour_channel_t<Colour>>)
constexpr bool is_transparent(const Colour& col) {
    return (get_alpha(col) == 0);
}

template <colour_with_alpha Colour>
void set_alpha(Colour& col, const colour_channel_t<Colour>& alpha_value) {
    return colour_traits<Colour>::set_alpha(col, alpha_value);
}

template <colour_with_alpha Colour>
constexpr without_alpha_t<Colour> remove_alpha(const Colour& col) {
    return colour_traits<Colour>::remove_alpha(col);
}

template <colour_alpha_capable Colour>
constexpr with_alpha_t<Colour> add_alpha(const Colour& col) {
    return colour_traits<Colour>::add_alpha(col);
}

template <colour_alpha_capable Colour>
constexpr with_alpha_t<Colour> add_alpha(const Colour& col, const colour_channel_t<Colour>& alpha_value) {
    return colour_traits<Colour>::add_alpha(col, alpha_value);
}

} // namespace rol
