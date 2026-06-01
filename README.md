# koillection_cli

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
koillection [--output text|json] [--config <path>] <command> <subcommand> [options]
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
```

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

All commands accept `--output json` to emit machine-readable JSON instead of the default plain-text output:

```sh
koillection --output json collections list
```
