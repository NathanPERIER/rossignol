
#pragma once

#include "rossignol/image/generic.hh"
#include "rossignol/utils/typing/functional.hh"
#include "rossignol/utils/typing/variant.hh"


namespace rol::generic::detail {

/*--------------------+
|  Image types        |
+--------------------*/

/// @brief matches one of the image types in the generic image variant
template <typename Image>
concept pipeline_specific_image = rol::variant_alternative<Image, rol::generic::image>;

/// @brief return type of an operator, either the geenric image or one of its sub-types
template <typename Image>
concept pipeline_return_type = std::same_as<rol::generic::image, Image> || pipeline_specific_image<Image>;


/*--------------------+
|  Generators         |
+--------------------*/

/// @brief helper that matches any callable returning a generic image or one of its sub-types
template <typename Generator, typename... Args>
concept pipeline_image_generator = std::invocable<const Generator, Args...> && pipeline_return_type<std::invoke_result_t<const Generator, Args...>>;


/*--------------------+
|  Operators          |
+--------------------*/

/// @brief operator that takes a constant generic image as input
template <typename Op>
concept pipeline_generic_image_operator_cref = pipeline_image_generator<Op, const rol::generic::image&>;

/// @brief operator that takes an editable generic image as input
template <typename Op>
concept pipeline_generic_image_operator_ref = pipeline_image_generator<Op, rol::generic::image&> || pipeline_generic_image_operator_cref<Op>;

/// @brief operator that takes a constant sub-type of the generic image as input
template <typename Op, typename Colour>
concept pipeline_specific_image_operator_cref = pipeline_specific_image<rol::basic_image<Colour>> && pipeline_image_generator<Op, const rol::basic_image<Colour>&>;

/// @brief operator that takes an editable sub-type of the generic image as input
template <typename Op, typename Colour>
concept pipeline_specific_image_operator_ref = (pipeline_specific_image<rol::basic_image<Colour>> && pipeline_image_generator<Op, rol::basic_image<Colour>&>) || pipeline_specific_image_operator_cref<Op, Colour>;


/*--------------------+
|  Sinks              |
+--------------------*/

/// @brief sink that takes a generic image as input
template <typename Sink>
concept pipeline_generic_image_sink = rol::yield_invocable<Sink, void, const rol::generic::image&>;

/// @brief sink that takes a generic image as input
template <typename Sink, typename Colour>
concept pipeline_specific_image_sink = pipeline_specific_image<rol::basic_image<Colour>> && rol::yield_invocable<Sink, void, const rol::basic_image<Colour>&>;

} // namespace rol::generic::detail


namespace rol::generic {

/// @brief enables "piping" a constant generic image to an operator
/// @tparam Op the operator type
/// @return the result of the operator (either a generic image or a sub-type)
template <detail::pipeline_generic_image_operator_cref Op>
auto operator|(const rol::generic::image& img, const Op& op) {
    return op(img);
}

/// @brief enables "piping" a constant generic image to an operator
/// @tparam Op the operator type
/// @return the result of the operator (either a generic image or a sub-type)
template <detail::pipeline_generic_image_operator_ref Op>
auto operator|(rol::generic::image& img, const Op& op) {
    return op(img);
}

/// @brief enables "piping" a constant generic image sub-type to an operator
/// @tparam Colour the type of the pixels in the image
/// @tparam Op the operator type
/// @return the result of the operator (either a generic image or a sub-type)
template <typename Colour, detail::pipeline_specific_image_operator_cref<Colour> Op>
auto operator|(const rol::basic_image<Colour>& img, const Op& op) {
    return op(img);
}

/// @brief enables "piping" a constant generic image sub-type to an operator
/// @tparam Colour the type of the pixels in the image
/// @tparam Op the operator type
/// @return the result of the operator (either a generic image or a sub-type)
template <typename Colour, detail::pipeline_specific_image_operator_ref<Colour> Op>
auto operator|(rol::basic_image<Colour>& img, const Op& op) {
    return op(img);
}

/// @brief enables "piping" a generic image to a sink
/// @tparam Sink the sink type
template <detail::pipeline_generic_image_sink Sink>
void operator>(const rol::generic::image& img, const Sink& sink) {
    sink(img);
}

/// @brief enables "piping" a generic image sub-type to a sink
/// @tparam Colour the type of the pixels in the image
/// @tparam Sink the sink type
template <typename Colour, detail::pipeline_specific_image_sink<Colour> Sink>
auto operator>(const rol::basic_image<Colour>& img, const Sink& sink) {
    sink(img);
}

} // namespace rol::generic
