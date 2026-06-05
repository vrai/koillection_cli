# koillection_cli

[![Built with Claude Code](https://img.shields.io/badge/built%20with-Claude%20Code-623CE4?logo=anthropic)](https://claude.ai/code)

> 🤖 This project was written entirely by [Claude Code](https://claude.ai/code) (Anthropic's AI coding agent) under human direction.

A read-only command-line client for [Koillection](https://koillection.github.io/).

## Building

```sh
git submodule update --init --recursive
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

Requires OpenSSL (`brew install openssl` on macOS).

## Configuration

Before using the CLI, create a config file with your Koillection instance URL and API bearer token.

**Config file location** (XDG Base Directory, same on Linux and macOS):

| Condition | Path |
|---|---|
| `$XDG_CONFIG_HOME` is set | `$XDG_CONFIG_HOME/koillection/config.toml` |
| Otherwise | `~/.config/koillection/config.toml` |

**Format:**

```toml
[api]
url = "https://koillection.example.com"
key  = "your-bearer-token"
```

The `url` is the base URL of your Koillection instance (no trailing slash). The `key` is a JWT bearer token obtained from the API.

The easiest way to set up config is with `config login`, which fetches a token from the API and writes it to the config file:

```sh
# First run — pass --url since no config exists yet
koillection config login --url https://koillection.example.com
Username: alice
Password:        ← input is hidden

# Subsequent logins reuse the URL from the existing config
koillection config login
```

You can also write the config file by hand or with `config set` if you already have a token:

```sh
koillection config set --url https://koillection.example.com --key <token>
koillection config show
```

A custom config path can be passed to any command with `--config`:

```sh
koillection --config /path/to/config.toml collections list
```

## Usage

```
koillection [--output color|text|json] [--config <path>] <command> <subcommand> [options]
```

### Collections

```sh
koillection collections list
koillection collections show <uuid>
```

### Items

```sh
koillection items list
koillection items list --collection <uuid>
koillection items list --tag <uuid>
koillection items show <uuid>
koillection items show --image <uuid>
```

Pass `--image` to fetch and render the item's photo directly in the terminal using the [Sixel](https://en.wikipedia.org/wiki/Sixel) graphics protocol. Requires a Sixel-capable terminal (e.g. iTerm2, foot, mlterm, WezTerm).

### Tags

```sh
koillection tags list
koillection tags show <uuid>
```

### Search

```sh
koillection search "query"
```

Searches item names and tag labels and prints combined results.

### Output format

The default output is colorized and formatted for the terminal. Two alternatives are available:

```sh
koillection --output text collections list   # plain text, no ANSI codes
koillection --output json collections list   # machine-readable JSON
```
