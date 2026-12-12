module;
#include <rfl.hpp>
#include <rfl/toml.hpp>

module config_toml;

std::string
to_toml(const SII_config_data& config)
{
  return rfl::toml::write(config);
}

std::optional<SII_config_data>
from_toml(const std::string& toml)
{
  auto config = rfl::toml::read<SII_config_data>(toml);
  if (!config) {
    return std::nullopt;
  }
  return config.value();
}
