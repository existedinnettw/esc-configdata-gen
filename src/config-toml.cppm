export module config_toml;

import std;
import esc_configdata;

export std::string
to_toml(const SII_config_data& config);

/**
 * @return std::nullopt if the input isn't a valid SII_config_data in TOML format
 */
export std::optional<SII_config_data>
from_toml(const std::string& toml);

// Implementation lives in src/config-toml.cpp, the only file that includes reflect-cpp (slow to compile)
