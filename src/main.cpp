import std;
import cli;
import config_toml;
import esc_configdata;
import util;

int
main(int argc, char** argv)
{
  auto options = parse_cli(argc, argv);
  if (!options) {
    std::cerr << options.error();
    return 1;
  }

  if (!options->decode_hex) {
    // Parse TOML from stdin
    SII_config_data config;
    try {
      std::stringstream buffer;
      buffer << std::cin.rdbuf();
      std::string input = buffer.str();
      if (input.empty()) {
        std::cerr << "Input is empty." << std::endl;
        return 1;
      }
      auto config_opt = from_toml(input);
      if (!config_opt) {
        std::cerr << "Failed to parse TOML." << std::endl;
        return 1;
      }
      config = config_opt.value();
    } catch (const std::exception& e) {
      std::cerr << "Failed to parse TOML: " << e.what() << std::endl;
      return 1;
    }
    auto raw_bits = to_raw(config);
    std::string hex = binaryToHexString(raw_bits.to_string());
    std::cout << hex << std::endl;
  } else {
    std::string raw_hex = *options->decode_hex; // e.g.0x050C08EE1027
    std::string raw_bin = hexToBinaryString(raw_hex);
    SII_config_data_bits raw_bits = SII_config_data_bits(raw_bin);

    SII_config_data config = from_raw(raw_bits);
    std::string toml = to_toml(config);
    std::cout << reverseBlocksOrderInToml(toml) << std::endl;
  }

  return 0;
}
