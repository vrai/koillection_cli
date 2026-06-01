#include "output/json_formatter.h"

#include <iostream>

#include "glaze/glaze.hpp"
#include "model/search_results.h"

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

void JsonFormatter::FormatItem(const model::Item& item) { Print(item); }

void JsonFormatter::FormatTags(const std::vector<model::Tag>& tags) {
  Print(tags);
}

void JsonFormatter::FormatTag(const model::Tag& tag) { Print(tag); }

void JsonFormatter::FormatSearchResults(const model::SearchResults& results) {
  Print(results);
}

}  // namespace koillection::output
