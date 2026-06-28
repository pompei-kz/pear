//
// Created by pompei on 2026-06-26.
//

#pragma once
#include <nlohmann/json.hpp>

namespace lang::ast::block {

  struct Block
  {
    virtual ~Block();

    virtual nlohmann::json toJson() = 0;
  };

} // namespace lang::ast::block
