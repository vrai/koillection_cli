#include "commands/items.h"

#include <optional>

#include "commands/command_utils.h"

namespace koillection::commands {

void ExecuteItemsList(client::IKoillectionClient& client,
                      output::IFormatter& formatter,
                      std::optional<std::string> collection_id,
                      std::optional<std::string> tag_id) {
  auto result = client.ListItems(std::move(collection_id), std::move(tag_id));
  if (!result.ok()) {
    throw CLI::RuntimeError(std::string(result.status().message()), 1);
  }
  formatter.FormatItems(*result);
}

void ExecuteItemsShow(client::IKoillectionClient& client,
                      output::IFormatter& formatter, const std::string& id) {
  auto result = client.GetItem(id);
  if (!result.ok()) {
    throw CLI::RuntimeError(std::string(result.status().message()), 1);
  }
  formatter.FormatItem(*result);
}

void RegisterItemsCommands(CLI::App& app, const std::string& output_format,
                           const std::string& config_path) {
  auto* sub = app.add_subcommand("items", "Work with items");
  sub->require_subcommand();

  // --- list ---
  auto* list_cmd = sub->add_subcommand("list", "List items");
  auto collection_id = std::make_shared<std::string>();
  auto tag_id = std::make_shared<std::string>();
  list_cmd->add_option("--collection", *collection_id,
                       "Filter by collection UUID");
  list_cmd->add_option("--tag", *tag_id, "Filter by tag UUID");
  list_cmd->callback([&output_format, &config_path, collection_id, tag_id]() {
    std::optional<std::string> coll = collection_id->empty()
                                          ? std::nullopt
                                          : std::make_optional(*collection_id);
    std::optional<std::string> tag =
        tag_id->empty() ? std::nullopt : std::make_optional(*tag_id);
    auto client = MakeClient(config_path);
    ExecuteItemsList(*client, *MakeFormatter(output_format), std::move(coll),
                     std::move(tag));
  });

  // --- show ---
  auto* show_cmd = sub->add_subcommand("show", "Show details for an item");
  auto id = std::make_shared<std::string>();
  show_cmd->add_option("id", *id, "Item UUID")->required();
  show_cmd->callback([&output_format, &config_path, id]() {
    auto client = MakeClient(config_path);
    ExecuteItemsShow(*client, *MakeFormatter(output_format), *id);
  });
}

}  // namespace koillection::commands
