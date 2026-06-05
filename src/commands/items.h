#pragma once

#include <optional>
#include <string>

#include "CLI/CLI.hpp"
#include "client/koillection_client.h"
#include "output/formatter.h"

namespace koillection::commands {

void RegisterItemsCommands(CLI::App& app, const std::string& output_format,
                           const std::string& config_path);

void ExecuteItemsList(client::KoillectionClient& client,
                      output::Formatter& formatter,
                      std::optional<std::string> collection_id,
                      std::optional<std::string> tag_id);
void ExecuteItemsShow(client::KoillectionClient& client,
                      output::Formatter& formatter, const std::string& id,
                      bool show_image = false);

}  // namespace koillection::commands
