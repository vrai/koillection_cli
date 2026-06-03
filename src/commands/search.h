#pragma once

#include <string>

#include "CLI/CLI.hpp"
#include "client/koillection_client.h"
#include "output/formatter.h"

namespace koillection::commands {

void RegisterSearchCommand(CLI::App& app, const std::string& output_format,
                           const std::string& config_path);

void ExecuteSearch(client::KoillectionClient& client,
                   output::Formatter& formatter, const std::string& query);

}  // namespace koillection::commands
