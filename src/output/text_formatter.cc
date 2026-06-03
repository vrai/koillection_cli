#include "output/text_formatter.h"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace koillection::output {

namespace {

void PrintField(std::string_view label, const std::string& value) {
  std::cout << "  " << label << ": " << value << '\n';
}

void PrintOptField(std::string_view label,
                   const std::optional<std::string>& value) {
  if (value) {
    PrintField(label, *value);
  }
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
  PrintOptField("Color", c.color);
  PrintField("Created", c.created_at);
  PrintOptField("Updated", c.updated_at);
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

void TextFormatter::FormatItem(const model::Item& item,
                               const std::vector<model::Datum>& data) {
  std::cout << item.name << '\n';
  PrintField("ID", item.id);
  PrintOptField("Collection", item.collection);
  PrintField("Visibility", item.visibility);
  PrintField("Quantity", std::to_string(item.quantity));
  PrintField("Created", item.created_at);
  PrintOptField("Updated", item.updated_at);

  std::vector<const model::Datum*> sorted;
  sorted.reserve(data.size());
  for (const auto& d : data) {
    sorted.push_back(&d);
  }
  std::ranges::sort(sorted, {}, [](const model::Datum* const d) {
    return d->position;
  });
  for (const auto* const d : sorted) {
    if (d->value) {
      PrintField(d->label, *d->value);
    }
  }
}

void TextFormatter::FormatTags(const std::vector<model::Tag>& tags) {
  if (tags.empty()) {
    std::cout << "(no tags)\n";
    return;
  }
  for (const auto& tag : tags) {
    std::cout << tag.id << "  " << tag.label << "  [" << tag.visibility
              << "]\n";
  }
}

void TextFormatter::FormatTag(const model::Tag& tag) {
  std::cout << tag.label << '\n';
  PrintField("ID", tag.id);
  PrintField("Visibility", tag.visibility);
  PrintOptField("Description", tag.description);
  PrintField("Created", tag.created_at);
  PrintOptField("Updated", tag.updated_at);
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
