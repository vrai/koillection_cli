#include <filesystem>
#include <iostream>
#include <string>

#include "CLI/CLI.hpp"
#include "absl/log/initialize.h"
#include "auth/auth.h"
#include "commands/collections.h"
#include "commands/command_utils.h"
#include "commands/items.h"
#include "commands/search.h"
#include "commands/tags.h"
#include "config/config.h"
#include "output/text_formatter.h"

int main(int argc, char** argv) {
  absl::InitializeLog();

  CLI::App app{"koillection — read-only CLI for Koillection"};
  app.require_subcommand();

  std::string output_format = "color";
  std::string config_path;
  app.add_option("--output", output_format,
                 "Output format: color (default), text, json")
      ->check([](const std::string& s) -> std::string {
        if (s == "text" || s == "color" || s == "json") {
          return "";
        }
        return "must be 'text', 'color', or 'json'";
      });
  app.add_option("--config", config_path,
                 "Path to config file (default: XDG config dir)");

  // config subcommand — local config management, not a Koillection API call.
  auto* const config_cmd =
      app.add_subcommand("config", "Manage local configuration");
  config_cmd->require_subcommand();

  auto* const config_show =
      config_cmd->add_subcommand("show", "Print current config");
  config_show->callback([&config_path]() {
    const auto path = config_path.empty()
                          ? koillection::config::DefaultConfigPath()
                          : std::filesystem::path{config_path};
    std::cout << "Config file: " << path << '\n';
    const auto cfg = koillection::config::LoadConfig(path);
    if (!cfg.ok()) {
      koillection::commands::Fail(cfg.status().message());
    }
    std::cout << "url: " << cfg->api_url << '\n';
    std::cout << "key: " << cfg->api_key << '\n';
  });

  // config login — fetch a JWT from the API and save it as the key.
  auto* const config_login =
      config_cmd->add_subcommand("login", "Obtain a JWT and save it to config");
  const auto login_url = std::make_shared<std::string>();
  const auto login_username = std::make_shared<std::string>();
  config_login->add_option(
      "--url", *login_url,
      "Koillection base URL (required if config has none)");
  config_login->add_option("--username", *login_username,
                           "Koillection username");
  config_login->callback([&config_path, login_url, login_username]() {
    const auto path = config_path.empty()
                          ? koillection::config::DefaultConfigPath()
                          : std::filesystem::path{config_path};

    // Resolve the URL: flag > existing config > error.
    std::string api_url = *login_url;
    if (api_url.empty()) {
      const auto existing = koillection::config::LoadConfig(path);
      if (!existing.ok()) {
        koillection::commands::Fail(
            "No URL provided and no existing config found. "
            "Pass --url <url> or run 'config set' first.");
      }
      api_url = existing->api_url;
    }

    // Resolve username: flag > prompt.
    std::string username = *login_username;
    if (username.empty()) {
      std::cout << "Username: " << std::flush;
      std::getline(std::cin, username);
    }

    const std::string password = koillection::auth::ReadPassword("Password: ");

    std::cout << "Authenticating with " << api_url << "...\n" << std::flush;

    const auto token =
        koillection::auth::FetchToken(api_url, username, password);
    if (!token.ok()) {
      koillection::commands::Fail(token.status().message());
    }

    const auto status = koillection::config::SaveConfig(
        {.api_url = api_url, .api_key = *token}, path);
    if (!status.ok()) {
      koillection::commands::Fail(status.message());
    }
    std::cout << "Token saved to " << path << '\n' << std::flush;
  });

  auto* const config_set =
      config_cmd->add_subcommand("set", "Write config values");
  const auto set_url = std::make_shared<std::string>();
  const auto set_key = std::make_shared<std::string>();
  config_set->add_option("--url", *set_url, "Koillection base URL")->required();
  config_set->add_option("--key", *set_key, "API bearer token")->required();
  config_set->callback([&config_path, set_url, set_key]() {
    const auto path = config_path.empty()
                          ? koillection::config::DefaultConfigPath()
                          : std::filesystem::path{config_path};
    const auto status = koillection::config::SaveConfig(
        {.api_url = *set_url, .api_key = *set_key}, path);
    if (!status.ok()) {
      koillection::commands::Fail(status.message());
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
