#pragma once

#include <string_view>

#include "absl/status/status.h"

namespace koillection::output {

// Decodes image_data (JPEG, PNG, or any format stb_image supports), resizes
// it to fit the current terminal width, and writes a Sixel escape sequence to
// stdout. Returns an error if the image cannot be decoded.
absl::Status DisplaySixelImage(std::string_view image_data);

}  // namespace koillection::output
