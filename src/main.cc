#include <filesystem>
#include <iostream>
#include <string>

#include "CLI/CLI.hpp"


#include "absl/log/initialize.h"
#include "commands/collections.h"
#include "commands/items.h"
#include "commands/search.h"
#include "commands/tags.h"
#include "config/config.h"
#include "output/text_formatter.h"

int main(int argc, char** argv) {
  absl::InitializeLog();

  CLI::App app{"koillection — read-only CLI for Koillection"};
  app.require_subcommand();

  std::string output_format = "text";
  std::string config_path;
  app.add_option("--output", output_format, "Output format: text (default), json")
      ->check([](const std::string& s) -> std::string {
        if (s == "text" || s == "json") return "";
        return "must be 'text' or 'json'";
      });
  app.add_option("--config", config_path,
                  "Path to config file (default: XDG config dir)");

  // config subcommand — local config management, not a Koillection API call.
  auto* config_cmd = app.add_subcommand("config", "Manage local configuration");
  config_cmd->require_subcommand();

  auto* config_show = config_cmd->add_subcommand("show", "Print current config");
  config_show->callback([&config_path]() {
    auto path = config_path.empty() ? koillection::config::DefaultConfigPath()
                                    : std::filesystem::path{config_path};
    std::cout << "Config file: " << path << '\n';
    auto cfg = koillection::config::LoadConfig(path);
    if (!cfg.ok()) {
      throw CLI::RuntimeError(std::string(cfg.status().message()), 1);
    }
    std::cout << "url: " << cfg->api_url << '\n';
    std::cout << "key: " << cfg->api_key << '\n';
  });

  auto* config_set = config_cmd->add_subcommand("set", "Write config values");
  auto set_url = std::make_shared<std::string>();
  auto set_key = std::make_shared<std::string>();
  config_set->add_option("--url", *set_url, "Koillection base URL")->required();
  config_set->add_option("--key", *set_key, "API bearer token")->required();
  config_set->callback([&config_path, set_url, set_key]() {
    auto path = config_path.empty() ? koillection::config::DefaultConfigPath()
                                    : std::filesystem::path{config_path};
    auto status = koillection::config::SaveConfig(
        {.api_url = *set_url, .api_key = *set_key}, path);
    if (!status.ok()) {
      throw CLI::RuntimeError(std::string(status.message()), 1);
    }
    std::cout << "Config written to " << path << '\n';
  });

  koillection::commands::RegisterCollectionsCommands(app, output_format,
                                                      config_path);
  koillection::commands::RegisterItemsCommands(app, output_format, config_path);
  koillection::commands::RegisterTagsCommands(app, output_format, config_path);
  koillection::commands::RegisterSearchCommand(app, output_format, config_path);

  CLI11_PARSE(app, argc, argv);
}
