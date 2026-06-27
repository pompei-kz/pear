//
// Created by pompei on 2026-06-27.
//

#pragma once
#include "lang/TokenRef.h"
#include "lang/ast/expr/Expr.h"

#include <memory>
#include <string>

namespace lang::ast::block::act {

  struct ActArg
  {
    std::string name;
    TokenRef    nameToken{};
    TokenRef    colonToken{};

    std::unique_ptr<expr::Expr> expr;
  };

} // namespace lang::ast::block::act