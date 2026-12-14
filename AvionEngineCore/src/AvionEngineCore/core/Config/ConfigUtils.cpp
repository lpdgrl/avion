#include "AvionEngineCore/core/Config/ConfigUtils.hpp"
#include "AvionEngineCore/macro.h"

#include <string>
#include <string_view>
#include <fstream>
#include <stdexcept>
#include <utility>
#include <charconv>

namespace avion::core::config
{
  
  namespace
  {
    auto Trim(std::string_view str) -> std::string_view
    {
        std::string_view pattern(" \n\r\t\v");
        auto first = str.find_first_not_of(pattern);
        auto last  = str.find_last_not_of(pattern);
        return str.substr(first,  last - first + 1);
    }
  }

  auto ReadConfig(std::filesystem::path const& path) -> EngineConfig
  {
    using namespace std::literals;

    std::ifstream file{path, std::ios::in};
    if (!file.is_open())
    {
      throw std::runtime_error(path.string() + "isn't  exist");
    }

    

    constexpr std::string_view shader_prefix("shader");
    std::string line;
    std::size_t number_line{};

    EngineConfig config;
    while (std::getline(file, line))
    {
      number_line++;
      if (line.empty())
      {
        continue;
      }

      auto trim_line = Trim(line);
      if (trim_line.starts_with("#"))
      {
        continue;
      }


      if (trim_line.starts_with(shader_prefix))
      {
        continue;
      }
      
      AV_LOG_DEBUG(std::format("trim line: {}", trim_line));
      auto first = trim_line.find('.');
      if (first == std::string::npos)
      {
        throw std::runtime_error(". isn't finds. line " + std::to_string(number_line));
      }

      auto last = trim_line.find_first_of(" ="sv, first + 1);
      if (last == std::string::npos)
      {
        throw std::runtime_error("space or = isn't finds. line " + std::to_string(number_line));
      }
      
      auto key = trim_line.substr(first + 1, last - first - 1);
      first = trim_line.find("=");
      if (first == std::string::npos)
      {
        throw std::runtime_error("= isn't finds. line " + std::to_string(number_line));
      }

      last = trim_line.find_first_not_of(" "sv, first + 1);
      if (last == std::string::npos)
      {
        throw std::runtime_error("space isn't finds. line " + std::to_string(number_line));
      }
      auto val_str = trim_line.substr(last, trim_line.size() - last);
      AV_LOG_DEBUG(std::format("key:{}, value:{}", key, val_str));

      if (key.starts_with("width"sv) || key.starts_with("height"sv))
      {
        auto& value = (key.starts_with("width"sv)) ? config.window_width : config.window_height;
        AV_ATTR_MAYBE_UNUSED auto ec = std::from_chars(val_str.begin(), val_str.end(), value);
      }
      else if (key.starts_with("title"sv))
      {
        config.window_title = val_str;
      }
      else if (key.starts_with("root"sv))
      {
        config.resources_root = val_str;
      }

    }
    return config;
  }
} // namespace avion::core::config
