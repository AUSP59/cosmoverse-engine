// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <chrono>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>

namespace cosmoverse {

enum class LogLevel { trace=0, debug, info, warn, error, off };

class Logger {
  std::mutex m_;
  LogLevel lvl_ = LogLevel::info;
  bool json_ = false;

  static const char* level_name(LogLevel l) {
    switch(l){
      case LogLevel::trace: return "trace";
      case LogLevel::debug: return "debug";
      case LogLevel::info:  return "info";
      case LogLevel::warn:  return "warn";
      case LogLevel::error: return "error";
      default: return "off";
    }
  }

  static std::string json_escape(const std::string& s){
    std::string out; out.reserve(s.size()+8);
    for(char c: s){
      switch(c){
        case '\"': out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\n': out += "\\n"; break;
        case '\r': out += "\\r"; break;
        case '\t': out += "\\t"; break;
        default: out += c; break;
      }
    }
    return out;
  }

public:
  void set_level(LogLevel l){ lvl_ = l; }
  void set_json(bool j){ json_ = j; }

  void log(LogLevel l, const std::string& msg){
    if (l < lvl_) return;
    auto now = std::chrono::system_clock::now();
    std::time_t tt = std::chrono::system_clock::to_time_t(now);
    std::ostringstream o;
    if (json_){
      o << "{"
        << "\"ts\":\"" << std::put_time(std::gmtime(&tt), "%FT%TZ") << "\","
        << "\"level\":\"" << level_name(l) << "\","
        << "\"msg\":\"" << json_escape(msg) << "\""
        << "}\n";
    } else {
      o << std::put_time(std::gmtime(&tt), "%FT%TZ")
        << " [" << level_name(l) << "] "
        << msg << "\n";
    }
    std::lock_guard<std::mutex> lk(m_);
    std::cerr << o.str();
  }
};

inline Logger& logger(){ static Logger L; return L; }
inline void log_info (const std::string& m){ logger().log(LogLevel::info , m); }
inline void log_warn (const std::string& m){ logger().log(LogLevel::warn , m); }
inline void log_err  (const std::string& m){ logger().log(LogLevel::error, m); }

} // namespace cosmoverse
