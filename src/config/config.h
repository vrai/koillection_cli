#pragma once

#include <filesystem>
#include <string>

#include "absl/status/status.h"
#include "absl/status/statusor.h"

namespace koillection::config {

struct Config final {
  std::string api_url;
  std::string api_key;
};

// Returns $XDG_CONFIG_HOME/koillection/config.toml, falling back to
// ~/.config/koillection/config.toml.
std::filesystem::path DefaultConfigPath();

absl::StatusOr<Config> LoadConfig(
    const std::filesystem::path& path = std::filesystem::path{});

absl::Status SaveConfig(
    const Config& config,
    const std::filesystem::path& path = std::filesystem::path{});

}  // namespace koillection::config
