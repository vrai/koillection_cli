#pragma once

#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>

#include "CLI/CLI.hpp"
#include "client/http_koillection_client.h"
#include "config/config.h"
#include "output/color_display_style.h"
#include "output/formatter.h"
#include "output/json_formatter.h"
#include "output/text_formatter.h"

namespace koillection::commands {

// CLI11 silently discards the message on RuntimeError, so we print it
// ourselves before throwing so the user can see what went wrong.
[[noreturn]] inline void Fail(std::string_view message) {
  std::cerr << "Error: " << message << '\n';
  throw CLI::RuntimeError(1);
}

inline std::unique_ptr<output::Formatter> MakeFormatter(
    const std::string& output_format) {
  if (output_format == "json") {
    return std::make_unique<output::JsonFormatter>();
  }
  if (output_format == "color") {
    return std::make_unique<output::TextFormatter>(
        std::make_unique<output::ColorDisplayStyle>());
  }
  return std::make_unique<output::TextFormatter>();
}

inline std::unique_ptr<client::HttpKoillectionClient> MakeClient(
    const std::string& config_path) {
  auto config = config::LoadConfig(config_path.empty()
                                       ? std::filesystem::path{}
                                       : std::filesystem::path{config_path});
  if (!config.ok()) {
    Fail(config.status().message());
  }
  return std::make_unique<client::HttpKoillectionClient>(std::move(*config));
}

}  // namespace koillection::commands
