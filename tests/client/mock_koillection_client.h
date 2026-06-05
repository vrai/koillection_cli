#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "client/koillection_client.h"
#include "gmock/gmock.h"
#include "model/collection.h"
#include "model/datum.h"
#include "model/item.h"
#include "model/search_results.h"
#include "model/tag.h"

namespace koillection::client {

class MockKoillectionClient final : public KoillectionClient {
 public:
  MOCK_METHOD(absl::StatusOr<std::vector<model::Collection>>, ListCollections,
              (), (override));
  MOCK_METHOD(absl::StatusOr<model::Collection>, GetCollection,
              (std::string_view id), (override));
  MOCK_METHOD(absl::StatusOr<std::vector<model::Item>>, ListItems,
              (std::optional<std::string> collection_id,
               std::optional<std::string> tag_id),
              (override));
  MOCK_METHOD(absl::StatusOr<model::Item>, GetItem, (std::string_view id),
              (override));
  MOCK_METHOD(absl::StatusOr<std::vector<model::Datum>>, ListItemData,
              (std::string_view item_id), (override));
  MOCK_METHOD(absl::StatusOr<std::string>, FetchRawBytes, (std::string_view path),
              (override));
  MOCK_METHOD(absl::StatusOr<std::vector<model::Tag>>, ListTags, (),
              (override));
  MOCK_METHOD(absl::StatusOr<model::Tag>, GetTag, (std::string_view id),
              (override));
  MOCK_METHOD(absl::StatusOr<model::SearchResults>, Search,
              (std::string_view query), (override));
};

}  // namespace koillection::client
