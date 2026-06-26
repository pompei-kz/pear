//
// Created by pompei on 2026-06-26.
//

#pragma once
#include "lang/TokenKind.h"
#include "lang/Tokens.h"

#include <cstdint>
#include <string>
#include <vector>

namespace lang {

  struct Tok
  {
    TokenKind   kind;
    std::string text;
    uint32_t    positionToken;
    uint32_t    positionClose;
  };

  // Прогоняет токенайзер и собирает все токены в линейный список (через positionNext).
  std::vector<Tok> lex(Tokens &tokens);

  std::vector<Tok> lex(const std::string &src);

  std::vector<TokenKind> kinds(const std::vector<Tok> &tokVec);

  bool hasDiag(const Tokens &tokens, const DiagnosticMsgCode code);

} // namespace lang
