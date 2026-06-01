#include "commands/search.h"

#include "commands/command_utils.h"

namespace koillection::commands {

void ExecuteSearch(client::IKoillectionClient& client,
                   output::IFormatter& formatter, const std::string& query) {
  const auto result = client.Search(query);
  if (!result.ok()) {
    throw CLI::RuntimeError(std::string(result.status().message()), 1);
  }
  formatter.FormatSearchResults(*result);
}

void RegisterSearchCommand(CLI::App& app, const std::string& output_format,
                           const std::string& config_path) {
  auto* const sub = app.add_subcommand("search", "Search items and tags");
  const auto query = std::make_shared<std::string>();
  sub->add_option("query", *query, "Search query")->required();
  sub->callback([&output_format, &config_path, query]() {
    const auto client = MakeClient(config_path);
    ExecuteSearch(*client, *MakeFormatter(output_format), *query);
  });
}

}  // namespace koillection::commands
