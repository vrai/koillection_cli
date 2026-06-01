#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include "CLI/CLI.hpp"
#include "client/i_koillection_client.h"
#include "model/collection.h"
#include "output/i_formatter.h"

namespace koillection::commands {

void RegisterCollectionsCommands(CLI::App& app,
                                 const std::string& output_format,
                                 const std::string& config_path);

// Testable core logic — decoupled from CLI and config loading.
void ExecuteCollectionsList(client::IKoillectionClient& client,
                            output::IFormatter& formatter);
void ExecuteCollectionsShow(client::IKoillectionClient& client,
                            output::IFormatter& formatter,
                            const std::string& id);

}  // namespace koillection::commands
