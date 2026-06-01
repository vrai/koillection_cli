#pragma once

#include <vector>

#include "glaze/glaze.hpp"
#include "model/item.h"
#include "model/tag.h"

namespace koillection::model {

struct SearchResults final {
  std::vector<Item> items;
  std::vector<Tag> tags;
};

}  // namespace koillection::model

template <>
struct glz::meta<koillection::model::SearchResults> {
  using T = koillection::model::SearchResults;
  static constexpr auto value =
      glz::object("items", &T::items, "tags", &T::tags);
};
