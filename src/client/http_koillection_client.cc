#include "client/http_koillection_client.h"

#include <string>
#include <vector>

#include "absl/log/log.h"
#include "absl/strings/str_cat.h"
#include "absl/strings/str_format.h"
#include "glaze/glaze.hpp"
#include "httplib.h"
#include "model/api_list.h"
#include "model/collection.h"
#include "model/item.h"
#include "model/tag.h"

namespace koillection::client {

namespace {
constexpr glz::opts kParseOpts{.error_on_unknown_keys = false};
}  // namespace

HttpKoillectionClient::HttpKoillectionClient(config::Config config)
    : config_(std::move(config)) {}

template <typename T>
absl::StatusOr<T> HttpKoillectionClient::Parse(const std::string& body) const {
  T obj{};
  auto err = glz::read<kParseOpts>(obj, body);
  if (err) {
    return absl::InvalidArgumentError(
        absl::StrCat("JSON parse error: ", glz::format_error(err, body)));
  }
  return obj;
}

absl::StatusOr<std::string> HttpKoillectionClient::Get(
    std::string_view path) const {
  httplib::Client http(config_.api_url);
  http.set_bearer_token_auth(config_.api_key);
  http.set_follow_location(true);

  LOG(INFO) << "GET " << config_.api_url << path;

  auto response = http.Get(std::string(path));
  if (!response) {
    return absl::UnavailableError(absl::StrCat(
        "Request failed: ", httplib::to_string(response.error())));
  }
  if (response->status != 200) {
    return absl::InternalError(absl::StrFormat(
        "HTTP %d from %s%s", response->status, config_.api_url, path));
  }
  return response->body;
}

template <typename T>
absl::StatusOr<std::vector<T>> HttpKoillectionClient::FetchAll(
    std::string_view path) const {
  std::vector<T> all;
  int page = 1;

  while (true) {
    auto body = Get(absl::StrCat(path, "?page=", page));
    if (!body.ok()) return body.status();

    auto list = Parse<model::ApiList<T>>(*body);
    if (!list.ok()) return list.status();

    all.insert(all.end(), std::make_move_iterator(list->members.begin()),
               std::make_move_iterator(list->members.end()));

    if (static_cast<int>(all.size()) >= list->total_items) break;
    ++page;
  }

  return all;
}

absl::StatusOr<std::vector<model::Collection>>
HttpKoillectionClient::ListCollections() {
  return FetchAll<model::Collection>("/api/collections");
}

absl::StatusOr<model::Collection> HttpKoillectionClient::GetCollection(
    std::string_view id) {
  auto body = Get(absl::StrCat("/api/collections/", id));
  if (!body.ok()) return body.status();
  return Parse<model::Collection>(*body);
}

absl::StatusOr<std::vector<model::Item>> HttpKoillectionClient::ListItems(
    std::optional<std::string> collection_id,
    std::optional<std::string> tag_id) {
  std::string path = "/api/items";

  // API Platform filter parameters for server-side filtering.
  // Adjust if the Koillection instance uses different filter keys.
  if (collection_id) {
    path = absl::StrCat(path, "?collection=/api/collections/", *collection_id);
  } else if (tag_id) {
    path = absl::StrCat(path, "?tags=/api/tags/", *tag_id);
  }

  return FetchAll<model::Item>(path);
}

absl::StatusOr<model::Item> HttpKoillectionClient::GetItem(
    std::string_view id) {
  auto body = Get(absl::StrCat("/api/items/", id));
  if (!body.ok()) return body.status();
  return Parse<model::Item>(*body);
}

absl::StatusOr<std::vector<model::Tag>> HttpKoillectionClient::ListTags() {
  return FetchAll<model::Tag>("/api/tags");
}

absl::StatusOr<model::Tag> HttpKoillectionClient::GetTag(std::string_view id) {
  auto body = Get(absl::StrCat("/api/tags/", id));
  if (!body.ok()) return body.status();
  return Parse<model::Tag>(*body);
}

absl::StatusOr<model::SearchResults> HttpKoillectionClient::Search(
    std::string_view query) {
  // Koillection uses API Platform SearchFilter; exact parameter names depend
  // on the instance's filter configuration. Adjust if needed.
  auto items = FetchAll<model::Item>(
      absl::StrCat("/api/items?name=", query));
  if (!items.ok()) return items.status();

  auto tags = FetchAll<model::Tag>(
      absl::StrCat("/api/tags?label=", query));
  if (!tags.ok()) return tags.status();

  return model::SearchResults{.items = std::move(*items),
                               .tags = std::move(*tags)};
}

}  // namespace koillection::client
