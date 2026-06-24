//
// Created by pompei on 2026-06-24.
//

#pragma once
#include "TokenKind.h"

#include <stdexcept>
#include <string_view>
#include <unordered_map>
#include <unordered_set>

namespace lang {

  static const std::unordered_set<std::string_view> OPEN_IDS = {
      "if",     //
      "unit",   //
      "method", //
  };

  static const std::unordered_map<std::string_view, TokenKind> OPERATORS = {
      {"+", TokenKind::OpPlus},        {"++", TokenKind::OpPlusPlus}, {"-", TokenKind::OpMinus},        {"--", TokenKind::OpMinusMinus},
      {"<=", TokenKind::OpLessOrEq},   {"<", TokenKind::OpLess},      {">=", TokenKind::OpGreaterOrEq}, {">", TokenKind::OpGreater},
      {"/", TokenKind::OpDivide},      {"*", TokenKind::OpMul},       {"=", TokenKind::OpEq},           {"==", TokenKind::OpEqEq},
      {":", TokenKind::OpColon},       {";", TokenKind::OpSemicolon}, {":=", TokenKind::OpColonEq},     {",", TokenKind::OpComma},
      {"<=>", TokenKind::OpSpaceShip}, {"<>", TokenKind::OpDiamond},  {"!=", TokenKind::OpNotEq},       {"AND", TokenKind::OpAnd},
      {"OR", TokenKind::OpOr},         {"XOR", TokenKind::OpXor},     {"NOT", TokenKind::OpNot},
  };

  static const std::unordered_map<TokenKind, std::string_view> OPERATORS_REVERSE = [] {
    std::unordered_map<TokenKind, std::string_view> map;

    for (const auto &[text, kind] : OPERATORS) {
      auto [_, inserted] = map.emplace(kind, text);
      if (!inserted) {
        throw std::logic_error("DWAEo89V1c :: Duplicate TokenKind");
      }
    }

    return map;
  }();

} // namespace lang
