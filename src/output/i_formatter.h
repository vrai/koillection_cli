#pragma once

#include <vector>

#include "model/collection.h"
#include "model/datum.h"
#include "model/item.h"
#include "model/search_results.h"
#include "model/tag.h"

namespace koillection::output {

class IFormatter {
 public:
  virtual ~IFormatter() = default;

  virtual void FormatCollections(
      const std::vector<model::Collection>& collections) = 0;
  virtual void FormatCollection(const model::Collection& collection) = 0;

  virtual void FormatItems(const std::vector<model::Item>& items) = 0;
  virtual void FormatItem(const model::Item& item,
                          const std::vector<model::Datum>& data) = 0;

  virtual void FormatTags(const std::vector<model::Tag>& tags) = 0;
  virtual void FormatTag(const model::Tag& tag) = 0;

  virtual void FormatSearchResults(const model::SearchResults& results) = 0;
};

}  // namespace koillection::output
