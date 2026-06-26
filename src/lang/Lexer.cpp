//
// Created by pompei on 2026-06-26.
//

#include "Lexer.h"

namespace lang {
  void Lexer::put(std::filesystem::path path, std::unique_ptr<Tokens> tokens)
  {
    moduleContent_.emplace(std::move(path), std::move(tokens));
  }
} // namespace lang
