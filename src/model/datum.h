#pragma once

#include <optional>
#include <string>

#include "glaze/glaze.hpp"

namespace koillection::model {

struct Datum final {
  std::string label;
  std::optional<std::string> value;
  std::string type;
  int position{0};
};

}  // namespace koillection::model

template <>
struct glz::meta<koillection::model::Datum> {
  using T = koillection::model::Datum;
  static constexpr auto value = glz::object("label", &T::label, "value",
                                            &T::value, "type", &T::type,
                                            "position", &T::position);
};
