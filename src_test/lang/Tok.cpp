//
// Created by pompei on 2026-06-26.
//

#include "Tok.h"

namespace lang {

  std::vector<Tok> lex(Tokens &tokens)
  {
    tokens.tokenize();
    std::vector<Tok> result;
    if (tokens.tokenBytes().empty()) {
      return result;
    }
    uint32_t pos = 0;
    while (true) {
      const auto ref = tokens.tokenByPosition(pos);
      result.push_back({ref.kind, tokens.extractTokenText(ref), ref.positionToken, ref.positionClose});
      if (ref.positionNext == 0) {
        break;
      }
      pos = ref.positionNext;
    }
    return result;
  }

  std::vector<Tok> lex(const std::string &src)
  {
    Tokens tokens = Tokens::fromString(src);
    return lex(tokens);
  }

  std::vector<TokenKind> kinds(const std::vector<Tok> &tokVec)
  {
    std::vector<TokenKind> k;
    for (const Tok &t : tokVec) {
      k.push_back(t.kind);
    }
    return k;
  }

  bool hasDiag(const Tokens &tokens, const DiagnosticMsgCode code)
  {
    for (const lang::DiagnosticMsg &d : tokens.diagnostics()) {
      if (d.code == code) {
        return true;
      }
    }
    return false;
  }
} // lang