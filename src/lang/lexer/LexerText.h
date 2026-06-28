//
// Created by pompei on 2026-06-28.
//

#pragma once
#include "lang/ast/FileAst.h"

namespace lang::lexer {

  class LexerText
  {
    ast::FileAst *fileAst_;

  public:
    explicit LexerText(ast::FileAst *fileAst)
        : fileAst_(fileAst)
    {}

    std::string cutSpaces(const TokenRef &token) const;
  };

} // namespace lang::lexer