//
// Created by pompei on 2026-06-26.
//

#include "Lexer.h"

namespace lang {
  void Lexer::put(std::string path, std::unique_ptr<Tokens> tokens)
  {
    moduleContent_.insert_or_assign(std::move(path), std::move(tokens));
  }

  Tokens *Lexer::get(std::string_view path)
  {
    const auto it = moduleContent_.find(std::string(path));
    if (it == moduleContent_.end()) return nullptr;
    return it->second.get();
  }

  void Lexer::generateAst()
  {

  }
} // namespace lang
