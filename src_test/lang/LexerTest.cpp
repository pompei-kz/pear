//
// Created by pompei on 2026-06-26.
//

#include "lang/Lexer.h"

#include "lang/Tokens.h"
#include "util/util_header.h"

#include <gtest/gtest.h>

TEST(Lexer, SimpleAct)
{
  lang::Lexer lexer{};

  {
    std::unique_ptr<lang::Tokens> tokens = lang::Tokens::ptrFromString(DEDENT(R"END(
      unit Int4
        field data memory 4 bytes

        act addition(self: ThisUnit, other: ThisUnit) : ThisUnit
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

  lang::Tokens *tokens = lexer.getTokens("test");

  EXPECT_NE(tokens, nullptr);

  const lang::TokenRef ref = tokens->tokenByPosition(0);

  const std::string txt = tokens->extractTokenText(ref);

  std::cout << txt << std::endl;
}
