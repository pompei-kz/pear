//
// Created by pompei on 2026-06-27.
//

#pragma once
#include <nlohmann/json.hpp>

namespace lang::ast::expr {

  struct Expr
  {
    virtual ~Expr() {}

    virtual nlohmann::json toJson() = 0;
  };

} // namespace lang::ast::expr
