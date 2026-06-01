#pragma once

#include <vector>

#include "glaze/glaze.hpp"

namespace koillection::model {

template <typename T>
struct ApiList {
  std::vector<T> members;
  int total_items{0};
};

}  // namespace koillection::model

namespace glz {

template <typename T>
struct meta<koillection::model::ApiList<T>> {
  using V = koillection::model::ApiList<T>;
  static constexpr auto value =
      object("hydra:member", &V::members, "hydra:totalItems", &V::total_items);
};

}  // namespace glz
