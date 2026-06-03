#include "output/plain_display_style.h"

#include <iostream>

namespace koillection::output {

void PlainDisplayStyle::EmptyList(std::string_view noun) {
  std::cout << "(no " << noun << ")\n";
}

void PlainDisplayStyle::ListEntry(std::string_view id,
                                  std::string_view primary,
                                  std::string_view badge) {
  std::cout << id << "  " << primary << "  [" << badge << "]\n";
}

void PlainDisplayStyle::DetailHeader(std::string_view title) {
  std::cout << title << '\n';
}

void PlainDisplayStyle::Field(std::string_view label, std::string_view value) {
  std::cout << "  " << label << ": " << value << '\n';
}

void PlainDisplayStyle::SectionHeader(std::string_view title) {
  std::cout << title << ":\n";
}

void PlainDisplayStyle::SectionEntry(std::string_view id,
                                     std::string_view primary) {
  std::cout << "  " << id << "  " << primary << '\n';
}

}  // namespace koillection::output
