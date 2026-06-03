#pragma once

#include "output/display_style.h"

namespace koillection::output {

class ColorDisplayStyle final : public DisplayStyle {
 public:
  void EmptyList(std::string_view noun) override;
  void ListEntry(std::string_view id, std::string_view primary,
                 std::string_view badge) override;
  void DetailHeader(std::string_view title) override;
  void Field(std::string_view label, std::string_view value) override;
  void SectionHeader(std::string_view title) override;
  void SectionEntry(std::string_view id, std::string_view primary) override;

 private:
  static int TerminalWidth();
  // Prints text starting at column value_col, wrapping long lines back to
  // value_col so that continuation lines are visually attached to the label.
  static void PrintWrapped(std::string_view text, int value_col,
                           int terminal_width);
};

}  // namespace koillection::output
