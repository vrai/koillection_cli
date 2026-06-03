# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project

`koillection_cli` is a read-only C++23 command-line client for [Koillection](https://koillection.github.io/), a self-hosted collection manager. It communicates with the Koillection HTTP API (API Platform / JSON-LD) and deliberately supports no mutating operations.

## Build

```sh
git submodule update --init --recursive
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j$(nproc)
```

Requires OpenSSL as a system package (`brew install openssl` on macOS).

## Test

```sh
cmake --build build -j$(nproc) && ctest --test-dir build --output-on-failure
# Single test:
./build/tests/koillection_tests --gtest_filter='CollectionsListTest.PrintsCollectionsFromClient'
```

## Format

```sh
clang-format --style=Google -i $(find src tests -name '*.h' -o -name '*.cc')
```

## Dependencies (all Git submodules under `third_party/`)

| Library | Role |
|---|---|
| CLI11 | Command/subcommand parsing |
| cpp-httplib | HTTPS client (needs `CPPHTTPLIB_OPENSSL_SUPPORT`) |
| toml++ | Config file read/write |
| glaze | JSON deserialization (Glaze v2, `glz::opts{.error_on_unknown_keys = false}`) |
| abseil-cpp | `absl::Status`/`absl::StatusOr`, logging |
| googletest | Unit tests + GMock |

## Architecture

```
src/
  main.cc              Entry point; registers all subcommands and global flags
  config/              XDG-aware TOML config (URL + bearer token)
  client/
    i_koillection_client.h        Pure virtual interface — use this in tests
    http_koillection_client.h/.cc Concrete implementation; auto-paginates lists
  model/               Plain structs with glz::meta for JSON ↔ C++ field mapping
    api_list.h         ApiList<T> wraps hydra:member / hydra:totalItems responses
  output/
    i_formatter.h      Pure virtual interface — implement to add new output formats
    text_formatter     Human-readable stdout
    json_formatter     Glaze-serialized JSON stdout
  commands/
    command_utils.h    Shared MakeClient() / MakeFormatter() helpers
    collections/items/tags/search  Each exposes Register*Commands() + Execute*()
tests/
  client/mock_koillection_client.h   GMock stub for IKoillectionClient
  commands/*_test.cc                 Tests call Execute*() directly with the mock
```

### Key conventions

- **Adding a new output format**: implement `output::IFormatter` and add a branch to `MakeFormatter()` in `command_utils.h`.
- **Adding a new resource**: add a model header with `glz::meta`, a method to `IKoillectionClient` + `HttpKoillectionClient`, and a new `commands/` file following the existing pattern.
- **Error propagation**: `absl::StatusOr` through the client/command layer; callbacks throw `CLI::RuntimeError` so CLI11 sets the process exit code.
- **CLI11 option lifetime**: per-command option variables (e.g. UUID arguments) are `std::make_shared<std::string>()` captured by value in the callback to extend their lifetime past the registration function scope.
- **Glaze JSON-LD**: `member` and `totalItems` (no `hydra:` prefix — Koillection omits it in actual responses) are mapped via a `glz::meta` template specialisation in `model/api_list.h`. Unknown JSON-LD fields (`@context`, `@id`, `@type`) are silently ignored via `kParseOpts`.
- **Search**: implemented as parallel item + tag filter queries; exact API filter keys may need adjustment for a given Koillection instance.
