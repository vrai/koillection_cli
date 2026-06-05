#include "output/sixel_display.h"

#include <sys/ioctl.h>
#include <unistd.h>

#include <cstdint>
#include <iostream>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "absl/strings/str_cat.h"

// Headers only — bodies live in stb_impl.cc so that STBIR_RGBA is not
// redefined in this translation unit.
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Weverything"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wall"
#pragma GCC diagnostic ignored "-Wextra"
#endif
#include "stb/stb_image.h"
#include "stb/stb_image_resize2.h"
#ifdef __clang__
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace koillection::output {

namespace {

// Maps an 8-bit channel value into a 6-level index for the 6×6×6 colour cube.
int Quantize(uint8_t v) { return v * 5 / 255; }

// Returns the Sixel palette index for a quantized (0-5) RGB triplet.
int PaletteIndex(int r, int g, int b) { return r * 36 + g * 6 + b; }

int TerminalWidth() {
  struct winsize w{};
  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_col > 0) {
    return static_cast<int>(w.ws_col);
  }
  return 80;
}

// Encodes raw RGBA pixels as a Sixel stream written to stdout.
//
// Sixel format overview:
//   ESC P q  <palette-entries>  <sixel-bands>  ESC \
//
//   Palette entry:  #index;2;r;g;b   (r/g/b in 0-100)
//   Sixel band:     6 pixel rows encoded per character column
//   Colour select:  #index
//   Sixel char:     63 + (6-bit bitmask: bit 0 = top row of band)
//   Band CR:        $   (return to column 0 to overlay another colour)
//   Band NL:        -   (advance to the next 6-row band)
//   RLE:            !count char
void WriteSixel(const uint8_t* pixels, int width, int height) {
  std::cout << "\033Pq";

  // Emit the full 216-entry 6×6×6 palette (values in 0-100 range).
  for (int i = 0; i < 216; ++i) {
    const int b_lvl = i % 6;
    const int g_lvl = (i / 6) % 6;
    const int r_lvl = i / 36;
    std::cout << '#' << i << ";2;"
              << r_lvl * 100 / 5 << ';'
              << g_lvl * 100 / 5 << ';'
              << b_lvl * 100 / 5;
  }

  // Quantize all pixels to palette indices.
  const int npixels = width * height;
  std::vector<int> indexed(static_cast<size_t>(npixels));
  for (int i = 0; i < npixels; ++i) {
    indexed[i] = PaletteIndex(Quantize(pixels[i * 4]),
                              Quantize(pixels[i * 4 + 1]),
                              Quantize(pixels[i * 4 + 2]));
  }

  // Emit six-pixel-high bands.
  const int bands = (height + 5) / 6;
  for (int band = 0; band < bands; ++band) {
    // Accumulate per-colour column bitmasks for this band.
    std::unordered_map<int, std::vector<uint8_t>> colour_cols;
    for (int row = 0; row < 6; ++row) {
      const int y = band * 6 + row;
      if (y >= height) { break; }
      for (int x = 0; x < width; ++x) {
        const int c = indexed[y * width + x];
        auto& cols = colour_cols[c];
        if (cols.empty()) {
          cols.assign(static_cast<size_t>(width), 0);
        }
        cols[x] |= static_cast<uint8_t>(1 << row);
      }
    }

    // Emit each colour's row with RLE compression.
    bool first_colour = true;
    for (const auto& [colour, cols] : colour_cols) {
      if (!first_colour) { std::cout << '$'; }
      first_colour = false;
      std::cout << '#' << colour;

      int x = 0;
      while (x < width) {
        const char ch = static_cast<char>(63 + cols[x]);
        int run = 1;
        while (x + run < width && static_cast<char>(63 + cols[x + run]) == ch) {
          ++run;
        }
        if (run > 3) {
          std::cout << '!' << run << ch;
        } else {
          for (int k = 0; k < run; ++k) { std::cout << ch; }
        }
        x += run;
      }
    }
    std::cout << '-';
  }

  std::cout << "\033\\" << std::flush;
}

}  // namespace

absl::Status DisplaySixelImage(std::string_view image_data) {
  int width = 0;
  int height = 0;
  int channels = 0;
  const auto* const raw =
      reinterpret_cast<const stbi_uc*>(image_data.data());
  stbi_uc* const decoded = stbi_load_from_memory(
      raw, static_cast<int>(image_data.size()),
      &width, &height, &channels, 4);
  if (!decoded) {
    return absl::InvalidArgumentError(
        absl::StrCat("Failed to decode image: ", stbi_failure_reason()));
  }

  // Resize to fit the terminal. Most terminal emulators use an 8-10 px
  // character cell width; 8 is a conservative lower bound.
  const int max_px_width = TerminalWidth() * 8;
  const int out_w = (width > max_px_width) ? max_px_width : width;
  const int out_h = (width > max_px_width) ? height * max_px_width / width
                                           : height;

  if (out_w == width && out_h == height) {
    WriteSixel(decoded, width, height);
    stbi_image_free(decoded);
  } else {
    std::vector<uint8_t> resized(static_cast<size_t>(out_w * out_h * 4));
    stbir_resize_uint8_linear(decoded, width, height, 0,
                              resized.data(), out_w, out_h, 0,
                              STBIR_RGBA);
    stbi_image_free(decoded);
    WriteSixel(resized.data(), out_w, out_h);
  }

  return absl::OkStatus();
}

}  // namespace koillection::output
