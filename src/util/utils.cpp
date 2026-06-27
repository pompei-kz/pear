//
// Created by pompei on 2026-06-27.
//

#include "utils.h"

#include <iostream>

std::vector<std::vector<lang::TokenRef>> split_NL_OpSemicolon(const std::vector<lang::TokenRef> &tokenRefList)
{
  return split(tokenRefList, [](const lang::TokenRef &tokenRef) { //
    return tokenRef.kind == lang::TokenKind::NL || tokenRef.kind == lang::TokenKind::OpSemicolon;
  });
}

std::vector<std::vector<lang::TokenRef>> split_OpComma(const std::vector<lang::TokenRef> &tokenRefList)
{
  return split(tokenRefList, [](const lang::TokenRef &tokenRef) { //
    return tokenRef.kind == lang::TokenKind::OpComma;
  });
}

std::vector<std::vector<lang::TokenRef>> split(const std::vector<lang::TokenRef>                 &tokenRefList,
                                               const std::function<bool(const lang::TokenRef &)> &isSeparator)
{
  std::vector<std::vector<lang::TokenRef>> result;
  std::vector<lang::TokenRef>              current;

  for (auto &tokenRef : tokenRefList) {
    if (isSeparator(tokenRef)) {
      result.push_back(current);
      current.clear();
    } else {
      current.push_back(std::move(tokenRef));
    }
  }

  result.push_back(current);

  return result;
}

void printTokenSpan(const lang::Tokens *tokens, const std::span<const lang::TokenRef> &tokenRefSpan)
{
  for (const lang::TokenRef &tokenRef : tokenRefSpan) {
    std::string txt = tokens->extractTokenText(tokenRef);
    std::cout << txt; //<< std::endl;
  }
}

void splitFirst(const std::vector<lang::TokenRef>                 &source,          //
                const std::function<bool(const lang::TokenRef &)> &isSeparator,     //
                std::vector<lang::TokenRef>                       &out_beforeColon, //
                lang::TokenRef                                    &out_colon,       //
                std::vector<lang::TokenRef>                       &out_afterColon   //
)
{
  bool found = false;
  for (const lang::TokenRef &tokenRef : source) {

    if (isSeparator(tokenRef)) {
      found     = true;
      out_colon = tokenRef;
      continue;
    }

    if (found) {
      out_afterColon.push_back(tokenRef);
    } else {
      out_beforeColon.push_back(tokenRef);
    }
  }
}
