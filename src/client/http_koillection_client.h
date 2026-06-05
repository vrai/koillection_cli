#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "absl/status/statusor.h"
#include "client/koillection_client.h"
#include "config/config.h"
#include "model/api_list.h"

namespace koillection::client {

class HttpKoillectionClient final : public KoillectionClient {
 public:
  explicit HttpKoillectionClient(config::Config config);

  absl::StatusOr<std::vector<model::Collection>> ListCollections() override;
  absl::StatusOr<model::Collection> GetCollection(std::string_view id) override;
  absl::StatusOr<std::vector<model::Item>> ListItems(
      std::optional<std::string> collection_id,
      std::optional<std::string> tag_id) override;
  absl::StatusOr<model::Item> GetItem(std::string_view id) override;
  absl::StatusOr<std::vector<model::Datum>> ListItemData(
      std::string_view item_id) override;
  absl::StatusOr<std::string> FetchRawBytes(std::string_view path) override;
  absl::StatusOr<std::vector<model::Tag>> ListTags() override;
  absl::StatusOr<model::Tag> GetTag(std::string_view id) override;
  absl::StatusOr<model::SearchResults> Search(std::string_view query) override;

 private:
  // Performs a GET request against the API and returns the raw response body.
  absl::StatusOr<std::string> Get(std::string_view path) const;

  // Fetches all pages of a paginated list endpoint.
  template <typename T>
  absl::StatusOr<std::vector<T>> FetchAll(std::string_view path) const;

  // Deserializes a JSON body into T, ignoring unknown keys.
  template <typename T>
  absl::StatusOr<T> Parse(const std::string& body) const;

  config::Config config_;
};

}  // namespace koillection::client
