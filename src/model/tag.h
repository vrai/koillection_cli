#pragma once

#include <optional>
#include <string>

#include "glaze/glaze.hpp"

namespace koillection::model {

struct Tag final {
  std::string id;
  std::string label;
  std::optional<std::string> description;
  std::string visibility;
  std::string created_at;
  std::optional<std::string> updated_at;
};

}  // namespace koillection::model

template <>
struct glz::meta<koillection::model::Tag> {
  using T = koillection::model::Tag;
  static constexpr auto value =
      glz::object("id", &T::id, "label", &T::label, "description",
                  &T::description, "visibility", &T::visibility, "createdAt",
                  &T::created_at, "updatedAt", &T::updated_at);
};
