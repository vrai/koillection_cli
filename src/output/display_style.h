#pragma once

#include <string_view>

namespace koillection::output {

class DisplayStyle {
 public:
  virtual ~DisplayStyle() = default;

  // Printed when a list endpoint returns zero entries.
  virtual void EmptyList(std::string_view noun) = 0;

  // One row in a list view: short id, primary display name, bracketed badge.
  virtual void ListEntry(std::string_view id, std::string_view primary,
                         std::string_view badge) = 0;

  // Title line that opens a detail view.
  virtual void DetailHeader(std::string_view title) = 0;

  // A single key/value field within a detail view.
  virtual void Field(std::string_view label, std::string_view value) = 0;

  // A labelled section heading inside a compound view (e.g. search results).
  virtual void SectionHeader(std::string_view title) = 0;

  // One entry within a section: id and primary name, indented.
  virtual void SectionEntry(std::string_view id,
                             std::string_view primary) = 0;
};

}  // namespace koillection::output
