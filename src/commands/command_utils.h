#pragma once

#include <filesystem>
#include <memory>
#include <string>

#include "CLI/CLI.hpp"
#include "client/http_koillection_client.h"
#include "config/config.h"
#include "output/i_formatter.h"
#include "output/json_formatter.h"
#include "output/text_formatter.h"

namespace koillection::commands {

inline std::unique_ptr<output::IFormatter> MakeFormatter(
    const std::string& output_format) {
  if (output_format == "json") return std::make_unique<output::JsonFormatter>();
  return std::make_unique<output::TextFormatter>();
}

// Loads config and constructs an HTTP client. Throws CLI::RuntimeError on
// failure so CLI11 propagates the exit code correctly.
inline std::unique_ptr<client::HttpKoillectionClient> MakeClient(
    const std::string& config_path) {
  auto config = config::LoadConfig(config_path.empty()
                                       ? std::filesystem::path{}
                                       : std::filesystem::path{config_path});
  if (!config.ok()) {
    throw CLI::RuntimeError(std::string(config.status().message()), 1);
  }
  return std::make_unique<client::HttpKoillectionClient>(std::move(*config));
}

}  // namespace koillection::commands
