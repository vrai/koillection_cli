#include "commands/items.h"

#include <optional>

#include "commands/command_utils.h"

namespace koillection::commands {

void ExecuteItemsList(client::IKoillectionClient& client,
                      output::IFormatter& formatter,
                      std::optional<std::string> collection_id,
                      std::optional<std::string> tag_id) {
  const auto result =
      client.ListItems(std::move(collection_id), std::move(tag_id));
  if (!result.ok()) {
    Fail(result.status().message());
  }
  formatter.FormatItems(*result);
}

void ExecuteItemsShow(client::IKoillectionClient& client,
                      output::IFormatter& formatter, const std::string& id) {
  const auto item = client.GetItem(id);
  if (!item.ok()) {
    Fail(item.status().message());
  }
  const auto data = client.ListItemData(id);
  if (!data.ok()) {
    Fail(data.status().message());
  }
  formatter.FormatItem(*item, *data);
}

void RegisterItemsCommands(CLI::App& app, const std::string& output_format,
                           const std::string& config_path) {
  auto* const sub = app.add_subcommand("items", "Work with items");
  sub->require_subcommand();

  // --- list ---
  auto* const list_cmd = sub->add_subcommand("list", "List items");
  const auto collection_id = std::make_shared<std::string>();
  const auto tag_id = std::make_shared<std::string>();
  list_cmd->add_option("--collection", *collection_id,
                       "Filter by collection UUID");
  list_cmd->add_option("--tag", *tag_id, "Filter by tag UUID");
  list_cmd->callback([&output_format, &config_path, collection_id, tag_id]() {
    // const optionals: passed by value to ExecuteItemsList, which moves them
    // on to the client. Passing by value here incurs a copy, acceptable in a
    // CLI callback.
    const std::optional<std::string> coll =
        collection_id->empty() ? std::nullopt
                               : std::make_optional(*collection_id);
    const std::optional<std::string> tag =
        tag_id->empty() ? std::nullopt : std::make_optional(*tag_id);
    const auto client = MakeClient(config_path);
    ExecuteItemsList(*client, *MakeFormatter(output_format), coll, tag);
  });

  // --- show ---
  auto* const show_cmd =
      sub->add_subcommand("show", "Show details for an item");
  const auto id = std::make_shared<std::string>();
  show_cmd->add_option("id", *id, "Item UUID")->required();
  show_cmd->callback([&output_format, &config_path, id]() {
    const auto client = MakeClient(config_path);
    ExecuteItemsShow(*client, *MakeFormatter(output_format), *id);
  });
}

}  // namespace koillection::commands
