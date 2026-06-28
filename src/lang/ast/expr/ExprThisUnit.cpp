#include "ExprThisUnit.h"

namespace lang::ast::expr {

  nlohmann::json ExprThisUnit::toJson()
  {
    nlohmann::json j;
    j["1 type"] = "ExprThisUnit";
    return j;
  }
} // namespace lang::ast::expr