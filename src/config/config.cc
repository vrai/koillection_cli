#include "config/config.h"

#include <cstdlib>
#include <fstream>

#include "absl/strings/str_cat.h"
#include "toml++/toml.hpp"

namespace koillection::config {

std::filesystem::path DefaultConfigPath() {
  const char* xdg = std::getenv("XDG_CONFIG_HOME");
  std::filesystem::path base;
  if (xdg && *xdg) {
    base = xdg;
  } else {
    const char* home = std::getenv("HOME");
    base = home ? std::filesystem::path(home) / ".config"
                : std::filesystem::current_path();
  }
  return base / "koillection" / "config.toml";
}

absl::StatusOr<Config> LoadConfig(const std::filesystem::path& path) {
  const auto config_path = path.empty() ? DefaultConfigPath() : path;

  toml::table tbl;
  try {
    tbl = toml::parse_file(config_path.string());
  } catch (const toml::parse_error& e) {
    return absl::NotFoundError(
        absl::StrCat("Failed to parse config at '", config_path.string(),
                     "': ", std::string(e.description()),
                     "\nRun: koillection config set --url <url> --key <key>"));
  }
  Config config;

  if (const auto v = tbl["api"]["url"].value<std::string>()) {
    config.api_url = *v;
  } else {
    return absl::InvalidArgumentError("Missing [api].url in config file");
  }

  if (const auto v = tbl["api"]["key"].value<std::string>()) {
    config.api_key = *v;
  } else {
    return absl::InvalidArgumentError("Missing [api].key in config file");
  }

  return config;
}

absl::Status SaveConfig(const Config& config,
                        const std::filesystem::path& path) {
  const auto config_path = path.empty() ? DefaultConfigPath() : path;

  std::error_code ec;
  std::filesystem::create_directories(config_path.parent_path(), ec);
  if (ec) {
    return absl::InternalError(
        absl::StrCat("Failed to create config directory: ", ec.message()));
  }

  const auto tbl = toml::table{
      {"api", toml::table{{"url", config.api_url}, {"key", config.api_key}}}};

  std::ofstream file(config_path);
  if (!file) {
    return absl::InternalError(absl::StrCat(
        "Failed to open config file for writing: ", config_path.string()));
  }
  file << tbl << '\n';
  file.flush();
  if (!file.good()) {
    return absl::InternalError(
        absl::StrCat("Failed to write config: ", config_path.string()));
  }
  return absl::OkStatus();
}

}  // namespace koillection::config
