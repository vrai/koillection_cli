#include "output/color_display_style.h"

#include <sys/ioctl.h>
#include <unistd.h>

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "glaze/glaze.hpp"

namespace koillection::output {

namespace {

constexpr std::string_view kReset      = "\033[0m";
constexpr std::string_view kBold       = "\033[1m";
constexpr std::string_view kDim        = "\033[2m";
constexpr std::string_view kUnderline  = "\033[4m";
constexpr std::string_view kBoldCyan   = "\033[1;36m";
constexpr std::string_view kGray       = "\033[90m";
constexpr std::string_view kGreen      = "\033[32m";
constexpr std::string_view kYellow     = "\033[33m";

constexpr int kFieldIndent = 2;

}  // namespace

int ColorDisplayStyle::TerminalWidth() {
  struct winsize w{};
  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_col > 0) {
    return static_cast<int>(w.ws_col);
  }
  return 80;
}

void ColorDisplayStyle::PrintWrapped(std::string_view text, const int value_col,
                                     const int tw) {
  const int avail = tw - value_col;
  if (avail <= 0) {
    std::cout << text << '\n';
    return;
  }

  const std::string continuation(value_col, ' ');
  int remaining = avail;
  bool line_empty = true;

  size_t pos = 0;
  while (pos < text.size()) {
    // Skip spaces between words (but not newlines — those are hard breaks).
    while (pos < text.size() && text[pos] == ' ') {
      ++pos;
    }
    if (pos == text.size()) {
      break;
    }

    // Hard line break: re-indent and continue on the next line.
    if (text[pos] == '\n') {
      std::cout << '\n' << continuation;
      remaining = avail;
      line_empty = true;
      ++pos;
      continue;
    }

    // Find end of word (stop at space or newline).
    const size_t word_start = pos;
    while (pos < text.size() && text[pos] != ' ' && text[pos] != '\n') {
      ++pos;
    }
    const std::string_view word = text.substr(word_start, pos - word_start);
    const int word_len = static_cast<int>(word.size());

    // Soft wrap before this word if it won't fit (but never wrap a word that
    // fills the entire line — just let it overflow rather than loop forever).
    if (!line_empty && word_len + 1 > remaining && word_len < avail) {
      std::cout << '\n' << continuation;
      remaining = avail;
      line_empty = true;
    }

    if (!line_empty) {
      std::cout << ' ';
      --remaining;
    }
    std::cout << word;
    remaining -= word_len;
    line_empty = false;
  }
  std::cout << '\n';
}

void ColorDisplayStyle::EmptyList(std::string_view noun) {
  std::cout << kDim << "(no " << noun << ")" << kReset << '\n';
}

void ColorDisplayStyle::ListEntry(std::string_view id, std::string_view primary,
                                  std::string_view badge) {
  const std::string_view badge_color = (badge == "public") ? kGreen : kYellow;
  std::cout << kGray  << id      << kReset
            << "  "
            << kBold  << primary << kReset
            << "  ["  << badge_color << badge << kReset << "]\n";
}

void ColorDisplayStyle::DetailHeader(std::string_view title) {
  const int tw = TerminalWidth();
  // Separator length matches the title width, capped at the terminal width.
  const int sep_len = std::min(static_cast<int>(title.size()), tw);

  std::string separator;
  separator.reserve(sep_len * 3);  // "─" is 3 UTF-8 bytes
  for (int i = 0; i < sep_len; ++i) {
    separator += "─";
  }

  std::cout << '\n'
            << kBold << title     << kReset << '\n'
            << kDim  << separator << kReset << '\n';
}

void ColorDisplayStyle::Field(std::string_view label, std::string_view value) {
  const int tw = TerminalWidth();
  const int label_len = static_cast<int>(label.size());
  // value_col: column where the value starts (indent + label + ": ")
  const int value_col = kFieldIndent + label_len + 2;

  std::cout << std::string(kFieldIndent, ' ')
            << kBoldCyan << label << kReset
            << ": ";

  // JSON string arrays are displayed as a comma-separated list rather than
  // as raw JSON, which makes them much easier to read in a terminal.
  if (!value.empty() && value.front() == '[') {
    std::vector<std::string> items;
    if (!glz::read<glz::opts{}>(items, value)) {
      std::string joined;
      for (size_t i = 0; i < items.size(); ++i) {
        if (i > 0) {
          joined += ", ";
        }
        joined += items[i];
      }
      PrintWrapped(joined, value_col, tw);
      return;
    }
  }

  PrintWrapped(value, value_col, tw);
}

void ColorDisplayStyle::SectionHeader(std::string_view title) {
  std::cout << '\n' << kBold << kUnderline << title << kReset << '\n';
}

void ColorDisplayStyle::SectionEntry(std::string_view id,
                                     std::string_view primary) {
  std::cout << "  " << kGray << id << kReset << "  " << primary << '\n';
}

}  // namespace koillection::output
