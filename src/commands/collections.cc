#include "commands/collections.h"

#include "commands/command_utils.h"

namespace koillection::commands {

void ExecuteCollectionsList(client::IKoillectionClient& client,
                            output::IFormatter& formatter) {
  const auto result = client.ListCollections();
  if (!result.ok()) {
    throw CLI::RuntimeError(std::string(result.status().message()), 1);
  }
  formatter.FormatCollections(*result);
}

void ExecuteCollectionsShow(client::IKoillectionClient& client,
                            output::IFormatter& formatter,
                            const std::string& id) {
  const auto result = client.GetCollection(id);
  if (!result.ok()) {
    throw CLI::RuntimeError(std::string(result.status().message()), 1);
  }
  formatter.FormatCollection(*result);
}

void RegisterCollectionsCommands(CLI::App& app,
                                 const std::string& output_format,
                                 const std::string& config_path) {
  auto* const sub = app.add_subcommand("collections", "Work with collections");
  sub->require_subcommand();

  auto* const list_cmd = sub->add_subcommand("list", "List all collections");
  list_cmd->callback([&output_format, &config_path]() {
    const auto client = MakeClient(config_path);
    ExecuteCollectionsList(*client, *MakeFormatter(output_format));
  });

  auto* const show_cmd =
      sub->add_subcommand("show", "Show details for a collection");
  // Shared ownership extends the string's lifetime past this function's scope.
  const auto id = std::make_shared<std::string>();
  show_cmd->add_option("id", *id, "Collection UUID")->required();
  show_cmd->callback([&output_format, &config_path, id]() {
    const auto client = MakeClient(config_path);
    ExecuteCollectionsShow(*client, *MakeFormatter(output_format), *id);
  });
}

}  // namespace koillection::commands
