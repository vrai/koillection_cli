#include "output/text_formatter.h"

#include <iostream>
#include <string>

#include "absl/strings/str_join.h"

namespace koillection::output {

namespace {

void PrintField(std::string_view label, const std::string& value) {
  std::cout << "  " << label << ": " << value << '\n';
}

void PrintOptField(std::string_view label,
                    const std::optional<std::string>& value) {
  if (value) PrintField(label, *value);
}

}  // namespace

void TextFormatter::FormatCollections(
    const std::vector<model::Collection>& collections) {
  if (collections.empty()) {
    std::cout << "(no collections)\n";
    return;
  }
  for (const auto& c : collections) {
    std::cout << c.id << "  " << c.title << "  [" << c.visibility << "]\n";
  }
}

void TextFormatter::FormatCollection(const model::Collection& c) {
  std::cout << c.title << '\n';
  PrintField("ID", c.id);
  PrintField("Visibility", c.visibility);
  PrintOptField("Description", c.description);
  PrintOptField("Color", c.color);
  PrintField("Created", c.created_at);
  PrintField("Updated", c.updated_at);
}

void TextFormatter::FormatItems(const std::vector<model::Item>& items) {
  if (items.empty()) {
    std::cout << "(no items)\n";
    return;
  }
  for (const auto& item : items) {
    std::cout << item.id << "  " << item.name << "  [" << item.visibility
              << "]\n";
  }
}

void TextFormatter::FormatItem(const model::Item& item) {
  std::cout << item.name << '\n';
  PrintField("ID", item.id);
  PrintField("Collection", item.collection);
  PrintField("Visibility", item.visibility);
  PrintField("Quantity", std::to_string(item.quantity));
  if (!item.tags.empty()) {
    PrintField("Tags", absl::StrJoin(item.tags, ", "));
  }
  if (!item.data.empty()) {
    std::cout << "  Data:\n";
    for (const auto& d : item.data) {
      std::cout << "    " << d.label << ": " << d.value << '\n';
    }
  }
  PrintField("Created", item.created_at);
  PrintField("Updated", item.updated_at);
}

void TextFormatter::FormatTags(const std::vector<model::Tag>& tags) {
  if (tags.empty()) {
    std::cout << "(no tags)\n";
    return;
  }
  for (const auto& tag : tags) {
    std::cout << tag.id << "  " << tag.label << '\n';
  }
}

void TextFormatter::FormatTag(const model::Tag& tag) {
  std::cout << tag.label << '\n';
  PrintField("ID", tag.id);
  PrintOptField("Description", tag.description);
  PrintOptField("Color", tag.color);
  PrintField("Created", tag.created_at);
  PrintField("Updated", tag.updated_at);
}

void TextFormatter::FormatSearchResults(const model::SearchResults& results) {
  if (!results.items.empty()) {
    std::cout << "Items:\n";
    for (const auto& item : results.items) {
      std::cout << "  " << item.id << "  " << item.name << '\n';
    }
  }
  if (!results.tags.empty()) {
    std::cout << "Tags:\n";
    for (const auto& tag : results.tags) {
      std::cout << "  " << tag.id << "  " << tag.label << '\n';
    }
  }
  if (results.items.empty() && results.tags.empty()) {
    std::cout << "(no results)\n";
  }
}

}  // namespace koillection::output
