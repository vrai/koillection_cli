#pragma once

#include <string>
#include <string_view>

#include "absl/status/statusor.h"

namespace koillection::auth {

// POSTs credentials to /api/authentication_token and returns the JWT on
// success. Does not require an existing API key.
absl::StatusOr<std::string> FetchToken(std::string_view api_url,
                                        std::string_view username,
                                        std::string_view password);

// Reads a password from stdin with echo disabled. Writes the prompt to stdout.
std::string ReadPassword(std::string_view prompt);

}  // namespace koillection::auth
