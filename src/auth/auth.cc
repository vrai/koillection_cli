#include "auth/auth.h"

#include <termios.h>
#include <unistd.h>

#include <iostream>
#include <string>

#include "absl/strings/str_cat.h"
#include "absl/strings/str_format.h"
#include "glaze/glaze.hpp"
#include "httplib.h"

// Auth request/response types and their Glaze meta must be at file scope so
// that the glz::meta specialisations are in the enclosing namespace of glz.
namespace {
constexpr glz::opts kParseOpts{.error_on_unknown_keys = false};

struct LoginRequest final {
  std::string username;
  std::string password;
};

struct TokenResponse final {
  std::string token;
};
}  // namespace

template <>
struct glz::meta<LoginRequest> {
  using T = LoginRequest;
  static constexpr auto value =
      glz::object("username", &T::username, "password", &T::password);
};

template <>
struct glz::meta<TokenResponse> {
  using T = TokenResponse;
  static constexpr auto value = glz::object("token", &T::token);
};

namespace koillection::auth {

absl::StatusOr<std::string> FetchToken(std::string_view api_url,
                                       std::string_view username,
                                       std::string_view password) {
  const LoginRequest req{std::string(username), std::string(password)};
  std::string body;
  if (const auto werr = glz::write_json(req, body)) {
    return absl::InternalError(
        absl::StrCat("Failed to serialize login request: ",
                     glz::format_error(werr, body)));
  }

  const std::string url{api_url};
  httplib::Client http(url);
  http.set_follow_location(true);

  const auto response =
      http.Post("/api/authentication_token", body, "application/json");
  if (!response) {
    return absl::UnavailableError(
        absl::StrCat("Request failed: ", httplib::to_string(response.error())));
  }
  if (response->status == 401) {
    return absl::PermissionDeniedError("Invalid username or password");
  }
  if (response->status != 200) {
    return absl::InternalError(
        absl::StrFormat("HTTP %d from authentication endpoint: %s",
                        response->status, response->body));
  }

  TokenResponse tr;
  const auto err = glz::read<kParseOpts>(tr, response->body);
  if (err) {
    return absl::InternalError(
        absl::StrCat("Failed to parse token response: ",
                     glz::format_error(err, response->body)));
  }
  return tr.token;
}

std::string ReadPassword(std::string_view prompt) {
  struct termios old_tty{};
  tcgetattr(STDIN_FILENO, &old_tty);

  struct termios silent = old_tty;
  silent.c_lflag &= ~static_cast<tcflag_t>(ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &silent);

  std::cout << prompt << std::flush;
  std::string password;
  std::getline(std::cin, password);
  std::cout << '\n';

  tcsetattr(STDIN_FILENO, TCSANOW, &old_tty);
  return password;
}

}  // namespace koillection::auth
