#pragma once

#include <optional>
#include <string>

#include "CLI/CLI.hpp"
#include "client/i_koillection_client.h"
#include "output/i_formatter.h"

namespace koillection::commands {

void RegisterItemsCommands(CLI::App& app, const std::string& output_format,
                            const std::string& config_path);

void ExecuteItemsList(client::IKoillectionClient& client,
                      output::IFormatter& formatter,
                      std::optional<std::string> collection_id,
                      std::optional<std::string> tag_id);
void ExecuteItemsShow(client::IKoillectionClient& client,
                      output::IFormatter& formatter, const std::string& id);

}  // namespace koillection::commands
