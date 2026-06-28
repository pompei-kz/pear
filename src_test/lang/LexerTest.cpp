//
// Created by pompei on 2026-06-26.
//

#include "lang/Lexer.h"

#include "lang/Tokens.h"
#include "util/util_header.h"

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

TEST(Lexer, SimpleAct)
{
  lang::Lexer lexer{};

  {
    std::unique_ptr<lang::Tokens> tokens = lang::Tokens::ptrFromString(DEDENT(R"END(
      unit Int4
        field native [i32]

        act addition(self: ThisUnit, other: ThisUnit) -> ThisUnit
          native [
          |  %sum = add i32 %self, %other
          |  ret i32 %sum
          ]
        act_

      unit_
    )END"));

    tokens->tokenize();

    lexer.put("test", std::move(tokens));
  }

  lexer.generateAst();

  const nlohmann::json j = lexer.astToJson();

  std::cout << j.dump(2) << std::endl;
}
