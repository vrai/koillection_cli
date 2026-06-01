#pragma once

#include <optional>
#include <string>
#include <vector>

#include "glaze/glaze.hpp"

namespace koillection::model {

struct ItemDatum final {
  std::string type;
  std::string label;
  std::string value;
  int position{0};
};

struct Item final {
  std::string id;
  std::string name;
  std::string collection;  // IRI: /api/collections/<uuid>
  std::optional<std::string> image;
  std::string visibility;
  std::string created_at;
  std::string updated_at;
  std::vector<std::string> tags;  // IRIs: /api/tags/<uuid>
  std::vector<ItemDatum> data;
  int quantity{1};
};

}  // namespace koillection::model

template <>
struct glz::meta<koillection::model::ItemDatum> {
  using T = koillection::model::ItemDatum;
  static constexpr auto value = glz::object("type", &T::type, "label",
                                             &T::label, "value", &T::value,
                                             "position", &T::position);
};

template <>
struct glz::meta<koillection::model::Item> {
  using T = koillection::model::Item;
  static constexpr auto value = glz::object(
      "id", &T::id, "name", &T::name, "collection", &T::collection, "image",
      &T::image, "visibility", &T::visibility, "createdAt", &T::created_at,
      "updatedAt", &T::updated_at, "tags", &T::tags, "data", &T::data,
      "quantity", &T::quantity);
};
