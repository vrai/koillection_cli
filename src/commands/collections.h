#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include "CLI/CLI.hpp"
#include "client/koillection_client.h"
#include "model/collection.h"
#include "output/formatter.h"

namespace koillection::commands {

void RegisterCollectionsCommands(CLI::App& app,
                                 const std::string& output_format,
                                 const std::string& config_path);

// Testable core logic — decoupled from CLI and config loading.
void ExecuteCollectionsList(client::KoillectionClient& client,
                            output::Formatter& formatter);
void ExecuteCollectionsShow(client::KoillectionClient& client,
                            output::Formatter& formatter,
                            const std::string& id);

}  // namespace koillection::commands
