export module cli;

import std;

export struct Cli_options
{
  std::optional<std::string> decode_hex; // raw hex to decode, std::nullopt means encode from stdin
};

/**
 * Prints the help and exits on `--help`.
 * @return the parsed options, or the error message followed by the usage
 */
export std::expected<Cli_options, std::string>
parse_cli(int argc, char** argv);

// Implementation lives in src/cli.cpp, the only file that includes argparse.
// argparse can't be wrapped as a module itself: GCC rejects exposing its anonymous namespace entities.
