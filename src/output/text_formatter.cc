#include "output/text_formatter.h"

#include <algorithm>
#include <string>
#include <vector>

#include "output/plain_display_style.h"

namespace koillection::output {

TextFormatter::TextFormatter()
    : style_(std::make_unique<PlainDisplayStyle>()) {}

TextFormatter::TextFormatter(std::unique_ptr<DisplayStyle> style)
    : style_(std::move(style)) {}

void TextFormatter::FormatCollections(
    const std::vector<model::Collection>& collections) {
  if (collections.empty()) {
    style_->EmptyList("collections");
    return;
  }
  for (const auto& c : collections) {
    style_->ListEntry(c.id, c.title, c.visibility);
  }
}

void TextFormatter::FormatCollection(const model::Collection& c) {
  style_->DetailHeader(c.title);
  style_->Field("ID", c.id);
  style_->Field("Visibility", c.visibility);
  if (c.color) {
    style_->Field("Color", *c.color);
  }
  style_->Field("Created", c.created_at);
  if (c.updated_at) {
    style_->Field("Updated", *c.updated_at);
  }
}

void TextFormatter::FormatItems(const std::vector<model::Item>& items) {
  if (items.empty()) {
    style_->EmptyList("items");
    return;
  }
  for (const auto& item : items) {
    style_->ListEntry(item.id, item.name, item.visibility);
  }
}

void TextFormatter::FormatItem(const model::Item& item,
                               const std::vector<model::Datum>& data) {
  style_->DetailHeader(item.name);
  style_->Field("ID", item.id);
  if (item.collection) {
    style_->Field("Collection", *item.collection);
  }
  style_->Field("Visibility", item.visibility);
  style_->Field("Quantity", std::to_string(item.quantity));
  style_->Field("Created", item.created_at);
  if (item.updated_at) {
    style_->Field("Updated", *item.updated_at);
  }

  std::vector<const model::Datum*> sorted;
  sorted.reserve(data.size());
  for (const auto& d : data) {
    sorted.push_back(&d);
  }
  std::ranges::sort(sorted, {},
                    [](const model::Datum* const d) { return d->position; });
  for (const auto* const d : sorted) {
    if (d->value) {
      style_->Field(d->label, *d->value);
    }
  }
}

void TextFormatter::FormatTags(const std::vector<model::Tag>& tags) {
  if (tags.empty()) {
    style_->EmptyList("tags");
    return;
  }
  for (const auto& tag : tags) {
    style_->ListEntry(tag.id, tag.label, tag.visibility);
  }
}

void TextFormatter::FormatTag(const model::Tag& tag) {
  style_->DetailHeader(tag.label);
  style_->Field("ID", tag.id);
  style_->Field("Visibility", tag.visibility);
  if (tag.description) {
    style_->Field("Description", *tag.description);
  }
  style_->Field("Created", tag.created_at);
  if (tag.updated_at) {
    style_->Field("Updated", *tag.updated_at);
  }
}

void TextFormatter::FormatSearchResults(const model::SearchResults& results) {
  if (!results.items.empty()) {
    style_->SectionHeader("Items");
    for (const auto& item : results.items) {
      style_->SectionEntry(item.id, item.name);
    }
  }
  if (!results.tags.empty()) {
    style_->SectionHeader("Tags");
    for (const auto& tag : results.tags) {
      style_->SectionEntry(tag.id, tag.label);
    }
  }
  if (results.items.empty() && results.tags.empty()) {
    style_->EmptyList("results");
  }
}

}  // namespace koillection::output
