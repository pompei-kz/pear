//
// Created by pompei on 2026-06-27.
//

#include "LexerExpr.h"

#include "lang/ast/expr/ExprThisUnit.h"

namespace lang::lexer {

  std::unique_ptr<ast::expr::Expr> LexerExpr::parse(const std::vector<TokenRef> &tokenLine)
  {

    if (tokenLine.size() == 1) {

      std::string firstTxt = fileAst_->tokens()->extractTokenText(tokenLine[0]);

      if (firstTxt == "ThisUnit") {
        return std::make_unique<ast::expr::ExprThisUnit>();
      }

    }

    throw std::runtime_error("NF1L9PZ5mf :: Not impl yet full parser");
  }
} // namespace lang::lexer
