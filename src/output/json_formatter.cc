#include "output/json_formatter.h"

#include <iostream>
#include <vector>

#include "glaze/glaze.hpp"
#include "model/datum.h"
#include "model/item.h"
#include "model/search_results.h"

// ItemDetail and its glz::meta must be at file scope so the meta
// specialisation is in the enclosing namespace of glz.
namespace {
struct ItemDetail final {
  koillection::model::Item item;
  std::vector<koillection::model::Datum> data;
};
}  // namespace

template <>
struct glz::meta<ItemDetail> {
  using T = ItemDetail;
  static constexpr auto value = glz::object("item", &T::item, "data", &T::data);
};

namespace koillection::output {

namespace {
constexpr glz::opts kWriteOpts{.prettify = true};

template <typename T>
void Print(const T& value) {
  std::string buf;
  [[maybe_unused]] const auto err = glz::write<kWriteOpts>(value, buf);
  std::cout << buf << '\n';
}
}  // namespace

void JsonFormatter::FormatCollections(
    const std::vector<model::Collection>& collections) {
  Print(collections);
}

void JsonFormatter::FormatCollection(const model::Collection& collection) {
  Print(collection);
}

void JsonFormatter::FormatItems(const std::vector<model::Item>& items) {
  Print(items);
}

void JsonFormatter::FormatItem(const model::Item& item,
                               const std::vector<model::Datum>& data) {
  Print(ItemDetail{item, data});
}

void JsonFormatter::FormatTags(const std::vector<model::Tag>& tags) {
  Print(tags);
}

void JsonFormatter::FormatTag(const model::Tag& tag) { Print(tag); }

void JsonFormatter::FormatSearchResults(const model::SearchResults& results) {
  Print(results);
}

}  // namespace koillection::output
