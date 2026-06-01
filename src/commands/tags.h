#pragma once

#include <string>

#include "CLI/CLI.hpp"
#include "client/i_koillection_client.h"
#include "output/i_formatter.h"

namespace koillection::commands {

void RegisterTagsCommands(CLI::App& app, const std::string& output_format,
                           const std::string& config_path);

void ExecuteTagsList(client::IKoillectionClient& client,
                     output::IFormatter& formatter);
void ExecuteTagsShow(client::IKoillectionClient& client,
                     output::IFormatter& formatter, const std::string& id);

}  // namespace koillection::commands
