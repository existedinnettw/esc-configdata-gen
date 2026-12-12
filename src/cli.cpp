module;
#include <argparse/argparse.hpp>

module cli;

std::expected<Cli_options, std::string>
parse_cli(int argc, char** argv)
{
  argparse::ArgumentParser parser(argv[0]);

  auto& group = parser.add_mutually_exclusive_group(true);
  group.add_argument("-e", "--encode").flag().help("encode config from TOML format (stdin) to raw ESC config data");
  group.add_argument("-d", "--decode").help("decode raw ESC config data in hex format to TOML format");

  try {
    parser.parse_args(argc, argv);
  } catch (const std::exception& err) {
    return std::unexpected(std::string(err.what()) + "\n" + parser.help().str());
  }

  return Cli_options{ .decode_hex = parser.present("decode") };
}
