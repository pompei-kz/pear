//
// Created by pompei on 2026-06-27.
//

#include "LexerExpr.h"

#include "lang/TokenConstants.h"
#include "lang/ast/expr/ExprThisUnit.h"

namespace lang::lexer {

  std::unique_ptr<ast::expr::Expr> LexerExpr::parse(const std::span<const TokenRef> &tokenLine) const
  {

    if (tokenLine.size() == 1) {

      const std::string firstTxt = fileAst_->tokens()->extractTokenText(tokenLine[0]);

      if (firstTxt == THIS_UNIT) {
        return std::make_unique<ast::expr::ExprThisUnit>();
      }
    }

    throw std::runtime_error("NF1L9PZ5mf :: Not impl yet full parser");
  }
} // namespace lang::lexer
