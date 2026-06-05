#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "absl/status/statusor.h"
#include "model/collection.h"
#include "model/datum.h"
#include "model/item.h"
#include "model/search_results.h"
#include "model/tag.h"

namespace koillection::client {

class KoillectionClient {
 public:
  virtual ~KoillectionClient() = default;

  virtual absl::StatusOr<std::vector<model::Collection>> ListCollections() = 0;

  virtual absl::StatusOr<model::Collection> GetCollection(
      std::string_view id) = 0;

  // collection_id and tag_id are the short UUIDs, not the full IRIs.
  virtual absl::StatusOr<std::vector<model::Item>> ListItems(
      std::optional<std::string> collection_id,
      std::optional<std::string> tag_id) = 0;

  virtual absl::StatusOr<model::Item> GetItem(std::string_view id) = 0;

  virtual absl::StatusOr<std::vector<model::Datum>> ListItemData(
      std::string_view item_id) = 0;

  // Fetches raw bytes from a server-relative path (e.g. an image path).
  virtual absl::StatusOr<std::string> FetchRawBytes(
      std::string_view path) = 0;

  virtual absl::StatusOr<std::vector<model::Tag>> ListTags() = 0;

  virtual absl::StatusOr<model::Tag> GetTag(std::string_view id) = 0;

  // Searches items by name and tags by label, returning combined results.
  virtual absl::StatusOr<model::SearchResults> Search(
      std::string_view query) = 0;
};

}  // namespace koillection::client
