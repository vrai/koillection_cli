#include "client/http_koillection_client.h"

#include <algorithm>
#include <string>
#include <vector>

#include "absl/log/log.h"
#include "absl/strings/ascii.h"
#include "absl/strings/str_cat.h"
#include "absl/strings/str_format.h"
#include "glaze/glaze.hpp"
#include "httplib.h"
#include "model/api_list.h"
#include "model/collection.h"
#include "model/datum.h"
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
  const auto err = glz::read<kParseOpts>(obj, body);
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

  const auto response = http.Get(std::string(path));
  if (!response) {
    return absl::UnavailableError(
        absl::StrCat("Request failed: ", httplib::to_string(response.error())));
  }
  if (response->status == 401) {
    return absl::PermissionDeniedError(
        absl::StrFormat("HTTP 401 from %s%s — token expired or missing. "
                        "Run 'config login' to refresh. Body: %s",
                        config_.api_url, path, response->body));
  }
  if (response->status != 200) {
    return absl::InternalError(
        absl::StrFormat("HTTP %d from %s%s: %s", response->status,
                        config_.api_url, path, response->body));
  }
  return response->body;
}

template <typename T>
absl::StatusOr<std::vector<T>> HttpKoillectionClient::FetchAll(
    std::string_view path) const {
  std::vector<T> all;
  int page = 1;

  while (true) {
    const auto body = Get(absl::StrCat(path, "?page=", page));
    if (!body.ok()) {
      return body.status();
    }

    // list cannot be const: we move from list->members below.
    auto list = Parse<model::ApiList<T>>(*body);
    if (!list.ok()) {
      return list.status();
    }

    all.insert(all.end(), std::make_move_iterator(list->members.begin()),
               std::make_move_iterator(list->members.end()));

    if (static_cast<int>(all.size()) >= list->total_items) {
      break;
    }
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
  const auto body = Get(absl::StrCat("/api/collections/", id));
  if (!body.ok()) {
    return body.status();
  }
  return Parse<model::Collection>(*body);
}

absl::StatusOr<std::vector<model::Item>> HttpKoillectionClient::ListItems(
    std::optional<std::string> collection_id,
    std::optional<std::string> tag_id) {
  if (collection_id) {
    return FetchAll<model::Item>(
        absl::StrCat("/api/collections/", *collection_id, "/items"));
  }
  if (tag_id) {
    return FetchAll<model::Item>(absl::StrCat("/api/tags/", *tag_id, "/items"));
  }
  return FetchAll<model::Item>("/api/items");
}

absl::StatusOr<model::Item> HttpKoillectionClient::GetItem(
    std::string_view id) {
  const auto body = Get(absl::StrCat("/api/items/", id));
  if (!body.ok()) {
    return body.status();
  }
  return Parse<model::Item>(*body);
}

absl::StatusOr<std::string> HttpKoillectionClient::FetchRawBytes(
    std::string_view path) {
  if (!path.empty() && path.front() != '/') {
    return Get(absl::StrCat("/", path));
  }
  return Get(path);
}

absl::StatusOr<std::vector<model::Datum>> HttpKoillectionClient::ListItemData(
    std::string_view item_id) {
  return FetchAll<model::Datum>(absl::StrCat("/api/items/", item_id, "/data"));
}

absl::StatusOr<std::vector<model::Tag>> HttpKoillectionClient::ListTags() {
  return FetchAll<model::Tag>("/api/tags");
}

absl::StatusOr<model::Tag> HttpKoillectionClient::GetTag(std::string_view id) {
  const auto body = Get(absl::StrCat("/api/tags/", id));
  if (!body.ok()) {
    return body.status();
  }
  return Parse<model::Tag>(*body);
}

absl::StatusOr<model::SearchResults> HttpKoillectionClient::Search(
    std::string_view query) {
  // The API exposes no server-side search; filter client-side.
  const auto all_items = FetchAll<model::Item>("/api/items");
  if (!all_items.ok()) {
    return all_items.status();
  }

  const auto all_tags = FetchAll<model::Tag>("/api/tags");
  if (!all_tags.ok()) {
    return all_tags.status();
  }

  const std::string q = absl::AsciiStrToLower(query);
  const auto contains = [&q](std::string_view s) {
    return absl::AsciiStrToLower(s).find(q) != std::string::npos;
  };

  model::SearchResults results;
  std::ranges::copy_if(*all_items, std::back_inserter(results.items),
                       [&](const model::Item& i) { return contains(i.name); });
  std::ranges::copy_if(*all_tags, std::back_inserter(results.tags),
                       [&](const model::Tag& t) { return contains(t.label); });
  return results;
}

}  // namespace koillection::client
