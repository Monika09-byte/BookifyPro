#pragma once
#include <string>

namespace ansi {
  // Colors
  static constexpr const char* reset  = "\033[0m";
  static constexpr const char* bold   = "\033[1m";
  static constexpr const char* dim    = "\033[2m";
  static constexpr const char* red    = "\033[31m";
  static constexpr const char* green  = "\033[32m";
  static constexpr const char* yellow = "\033[33m";
  static constexpr const char* blue   = "\033[34m";
  static constexpr const char* magenta= "\033[35m";
  static constexpr const char* cyan   = "\033[36m";
  static constexpr const char* white  = "\033[37m";

  inline std::string ok(const std::string& s){ return std::string(green)+s+reset; }
  inline std::string warn(const std::string& s){ return std::string(yellow)+s+reset; }
  inline std::string err(const std::string& s){ return std::string(red)+s+reset; }
  inline std::string title(const std::string& s){ return std::string(bold)+blue+s+reset; }
  inline std::string emph(const std::string& s){ return std::string(bold)+s+reset; }
}
