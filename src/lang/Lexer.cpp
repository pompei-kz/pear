//
// Created by pompei on 2026-06-26.
//

#include "Lexer.h"

#include <ranges>

namespace lang {
  void Lexer::put(std::string path, std::unique_ptr<Tokens> tokens)
  {
    moduleContent_.insert_or_assign(std::move(path), std::make_unique<ast::FileAst>(std::move(tokens)));
  }

  Tokens *Lexer::getTokens(std::string_view path)
  {
    ast::FileAst *fileAst = getFileAst(path);
    if (!fileAst) return nullptr;
    return fileAst->tokens();
  }

  ast::FileAst *Lexer::getFileAst(std::string_view path)
  {
    const auto it = moduleContent_.find(std::string(path));
    if (it == moduleContent_.end()) return nullptr;
    return it->second.get();
  }

  void Lexer::generateAst()
  {
    for (const auto& value : moduleContent_ | std::views::values) {
      value->generateAst();
    }
  }

  nlohmann::json Lexer::astToJson()
  {
    nlohmann::json j;

    for (const auto& [name, fileAst] : moduleContent_) {
      j[name] = fileAst->toJson();
    }

    return j;
  }
} // namespace lang
