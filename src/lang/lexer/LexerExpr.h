//
// Created by pompei on 2026-06-27.
//

#pragma once
#include "lang/ast/FileAst.h"

namespace lang::lexer {
  class LexerExpr
  {
    ast::FileAst *fileAst_;

  public:
    explicit LexerExpr(ast::FileAst *fileAst)
        : fileAst_(fileAst)
    {}

    std::unique_ptr<ast::expr::Expr> parse(const std::vector<TokenRef> &tokenLine);
  };
} // namespace lang::lexer
