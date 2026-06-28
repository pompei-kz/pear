//
// Created by pompei on 2026-06-27.
//

#pragma once
#include "Expr.h"

namespace lang::ast::expr {

  struct ExprThisUnit : Expr
  {
    nlohmann::json toJson() override;
  };


} // namespace lang::ast::expr