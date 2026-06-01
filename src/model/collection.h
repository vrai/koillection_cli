#pragma once

#include <optional>
#include <string>

#include "glaze/glaze.hpp"

namespace koillection::model {

struct Collection final {
  std::string id;
  std::string title;
  std::optional<std::string> color;
  std::optional<std::string> image;
  std::string visibility;
  std::string created_at;
  std::optional<std::string> updated_at;
};

}  // namespace koillection::model

template <>
struct glz::meta<koillection::model::Collection> {
  using T = koillection::model::Collection;
  static constexpr auto value =
      glz::object("id", &T::id, "title", &T::title, "color", &T::color,
                  "image", &T::image, "visibility", &T::visibility,
                  "createdAt", &T::created_at, "updatedAt", &T::updated_at);
};
