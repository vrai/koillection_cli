#pragma once

#include "output/i_formatter.h"

namespace koillection::output {

class TextFormatter final : public IFormatter {
 public:
  void FormatCollections(
      const std::vector<model::Collection>& collections) override;
  void FormatCollection(const model::Collection& collection) override;

  void FormatItems(const std::vector<model::Item>& items) override;
  void FormatItem(const model::Item& item,
                  const std::vector<model::Datum>& data) override;

  void FormatTags(const std::vector<model::Tag>& tags) override;
  void FormatTag(const model::Tag& tag) override;

  void FormatSearchResults(const model::SearchResults& results) override;
};

}  // namespace koillection::output
