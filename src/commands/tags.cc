#include "commands/tags.h"

#include "commands/command_utils.h"

namespace koillection::commands {

void ExecuteTagsList(client::IKoillectionClient& client,
                     output::IFormatter& formatter) {
  const auto result = client.ListTags();
  if (!result.ok()) {
    throw CLI::RuntimeError(std::string(result.status().message()), 1);
  }
  formatter.FormatTags(*result);
}

void ExecuteTagsShow(client::IKoillectionClient& client,
                     output::IFormatter& formatter, const std::string& id) {
  const auto result = client.GetTag(id);
  if (!result.ok()) {
    throw CLI::RuntimeError(std::string(result.status().message()), 1);
  }
  formatter.FormatTag(*result);
}

void RegisterTagsCommands(CLI::App& app, const std::string& output_format,
                          const std::string& config_path) {
  auto* const sub = app.add_subcommand("tags", "Work with tags");
  sub->require_subcommand();

  auto* const list_cmd = sub->add_subcommand("list", "List all tags");
  list_cmd->callback([&output_format, &config_path]() {
    const auto client = MakeClient(config_path);
    ExecuteTagsList(*client, *MakeFormatter(output_format));
  });

  auto* const show_cmd = sub->add_subcommand("show", "Show details for a tag");
  const auto id = std::make_shared<std::string>();
  show_cmd->add_option("id", *id, "Tag UUID")->required();
  show_cmd->callback([&output_format, &config_path, id]() {
    const auto client = MakeClient(config_path);
    ExecuteTagsShow(*client, *MakeFormatter(output_format), *id);
  });
}

}  // namespace koillection::commands
