#pragma once

#include <optional>
#include <string>

#include "glaze/glaze.hpp"

namespace koillection::model {

struct Item final {
  std::string id;
  std::string name;
  int quantity{1};
  std::optional<std::string> collection;  // IRI: /api/collections/<uuid>
  std::optional<std::string> image;
  std::string visibility;
  std::string created_at;
  std::optional<std::string> updated_at;
};

}  // namespace koillection::model

template <>
struct glz::meta<koillection::model::Item> {
  using T = koillection::model::Item;
  static constexpr auto value = glz::object(
      "id", &T::id, "name", &T::name, "quantity", &T::quantity, "collection",
      &T::collection, "image", &T::image, "visibility", &T::visibility,
      "createdAt", &T::created_at, "updatedAt", &T::updated_at);
};
