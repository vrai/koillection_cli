#include "commands/collections.h"

#include <sstream>
#include <vector>

#include "absl/status/status.h"
#include "client/mock_koillection_client.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "model/collection.h"
#include "output/text_formatter.h"

namespace koillection::commands {
namespace {

using ::testing::Return;

model::Collection MakeCollection(std::string id, std::string title) {
  return {.id = std::move(id),
          .title = std::move(title),
          .visibility = "private",
          .created_at = "2024-01-01T00:00:00+00:00",
          .updated_at = "2024-01-01T00:00:00+00:00"};
}

TEST(CollectionsListTest, PrintsCollectionsFromClient) {
  client::MockKoillectionClient mock;
  output::TextFormatter formatter;

  std::vector<model::Collection> collections = {
      MakeCollection("abc", "Comics"),
      MakeCollection("def", "Books"),
  };
  EXPECT_CALL(mock, ListCollections()).WillOnce(Return(collections));

  // Redirect stdout to verify output.
  std::streambuf* const old = std::cout.rdbuf();
  std::ostringstream captured;
  std::cout.rdbuf(captured.rdbuf());

  ExecuteCollectionsList(mock, formatter);

  std::cout.rdbuf(old);
  EXPECT_THAT(captured.str(), ::testing::HasSubstr("Comics"));
  EXPECT_THAT(captured.str(), ::testing::HasSubstr("Books"));
}

TEST(CollectionsListTest, PropagatesClientError) {
  client::MockKoillectionClient mock;
  output::TextFormatter formatter;

  EXPECT_CALL(mock, ListCollections())
      .WillOnce(Return(absl::UnavailableError("connection refused")));

  EXPECT_THROW(ExecuteCollectionsList(mock, formatter), CLI::RuntimeError);
}

TEST(CollectionsShowTest, PrintsCollectionDetails) {
  client::MockKoillectionClient mock;
  output::TextFormatter formatter;

  EXPECT_CALL(mock, GetCollection("abc"))
      .WillOnce(Return(MakeCollection("abc", "Comics")));

  std::streambuf* const old = std::cout.rdbuf();
  std::ostringstream captured;
  std::cout.rdbuf(captured.rdbuf());

  ExecuteCollectionsShow(mock, formatter, "abc");

  std::cout.rdbuf(old);
  EXPECT_THAT(captured.str(), ::testing::HasSubstr("Comics"));
}

}  // namespace
}  // namespace koillection::commands
