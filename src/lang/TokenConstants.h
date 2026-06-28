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

  static const char *const NATIVE    = "native";
  static const char *const THIS_UNIT = "ThisUnit";

  static const char *const IF   = "if";
  static const char *const UNIT = "unit";
  static const char *const ACT  = "act";

  static const std::unordered_set<std::string_view> OPEN_IDS = {
      IF,
      UNIT,
      ACT,
  };

  static const std::unordered_map<std::string_view, TokenKind> OPERATORS = {
      {"+", TokenKind::OpPlus},        {"++", TokenKind::OpPlusPlus}, {"-", TokenKind::OpMinus},        {"--", TokenKind::OpMinusMinus},
      {"<=", TokenKind::OpLessOrEq},   {"<", TokenKind::OpLess},      {">=", TokenKind::OpGreaterOrEq}, {">", TokenKind::OpGreater},
      {"/", TokenKind::OpDivide},      {"*", TokenKind::OpMul},       {"=", TokenKind::OpEq},           {"==", TokenKind::OpEqEq},
      {":", TokenKind::OpColon},       {";", TokenKind::OpSemicolon}, {":=", TokenKind::OpColonEq},     {",", TokenKind::OpComma},
      {"<=>", TokenKind::OpSpaceShip}, {"<>", TokenKind::OpDiamond},  {"!=", TokenKind::OpNotEq},       {"AND", TokenKind::OpAnd},
      {"OR", TokenKind::OpOr},         {"XOR", TokenKind::OpXor},     {"NOT", TokenKind::OpNot},        {".", TokenKind::OpDot},
      {"..", TokenKind::OpDot2},       {"...", TokenKind::OpDot3},    {"->", TokenKind::OpArrowRight},  {"<-", TokenKind::OpArrowLeft}};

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

  /**
   * Восстанавливает длину токена-маркера (его нет в исходных данных токена - lengthBytes == 0).
   * Для операторов длина берётся из OPERATORS_REVERSE, для остальных маркеров она равна одному байту.
   */
  inline std::uint16_t marker_len(const TokenKind kind)
  {
    switch (kind) {
      case TokenKind::NL:
      case TokenKind::LParenthesis:
      case TokenKind::RParenthesis:
      case TokenKind::LBrace:
      case TokenKind::RBrace: return 1;
      default:
        if (const auto it = OPERATORS_REVERSE.find(kind); it != OPERATORS_REVERSE.end()) {
          return static_cast<std::uint16_t>(it->second.size());
        }
        return 0;
    }
  }

} // namespace lang
