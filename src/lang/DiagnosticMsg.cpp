//
// Created by pompei on 2026-06-24.
//

#include <lang/DiagnosticMsg.h>

#include <ostream>

namespace lang {

  namespace {
    std::string_view severityName(const DiagnosticMsgSeverity severity)
    {
      switch (severity) {
        case DiagnosticMsgSeverity::ERROR:   return "ERROR";
        case DiagnosticMsgSeverity::WARNING: return "WARNING";
        case DiagnosticMsgSeverity::INFO:    return "INFO";
      }
      return "UNKNOWN";
    }

    // Подставляет в текст значения параметров вида {KEY}.
    std::string substitute(const std::string &text, const std::pmr::unordered_map<std::string, std::string> &params)
    {
      std::string result = text;
      for (const auto &[key, value] : params) {
        const std::string placeholder = "{" + key + "}";
        for (std::size_t pos = result.find(placeholder); pos != std::string::npos; pos = result.find(placeholder, pos)) {
          result.replace(pos, placeholder.size(), value);
          pos += value.size();
        }
      }
      return result;
    }
  } // namespace

  std::ostream &operator<<(std::ostream &out, const DiagnosticMsg &msg)
  {
    out << severityName(msg.severity) << ": " << substitute(msg.msg, msg.msg_params) << '\n';
    for (const auto &line : msg.lines) {
      out << line << '\n';
    }
    return out;
  }
} // namespace lang
