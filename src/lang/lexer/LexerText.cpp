//
// Created by pompei on 2026-06-28.
//

#include "LexerText.h"

namespace lang::lexer {
  std::string LexerText::cutSpaces(const TokenRef &token) const
  {
    const std::string text = fileAst_->tokens()->extractTokenText(token);

    std::string result;
    result.reserve(text.size());

    std::string_view sv{text};

    while (!sv.empty()) {
      const std::size_t pos = sv.find('\n');
      std::string_view  line;

      if (pos == std::string_view::npos) {
        line = sv;
        sv   = {};
      } else {
        line = sv.substr(0, pos);
        sv.remove_prefix(pos + 1);
      }

      if (const std::size_t pipe = line.find('|'); pipe != std::string_view::npos) {
        line.remove_prefix(pipe + 1);
      }

      result.append(line);

      if (pos != std::string_view::npos) {
        result.push_back('\n');
      }
    }

    return result;
  }
} // namespace lang::lexer