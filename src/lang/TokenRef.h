//
// Created by pompei on 2026-06-24.
//

#pragma once
#include "TokenKind.h"

#include <cstdint>

namespace lang {

  /**
   * Здесь храниться указание где нужно читать те или иные данные токена.
   */
  struct TokenRef
  {
    /**
     * Соответствует kind из доки TokenKind
     */
    TokenKind kind = TokenKind::NONE;

    /**
     * Длинна токена в байтах в исходном тексте
     */
    uint16_t length;

    /**
     * Соответствует POSITION из доки TokenKind
     */
    uint32_t positionTxt;

    /**
     * Позиция этого токена в байтах в массиве токенов
     */
    uint32_t positionToken;

    /**
     * Позиция токена, который закрывает данный токен - соответствует PositionClose из доки TokenKind.
     */
    uint32_t positionClose;

    /**
     * Позиция следующего токена. 0 - обозначает, что это последний токен
     */
    uint32_t positionNext;

    bool hasChildren() const { return positionClose > 0; }

    bool isID() const { return kind == TokenKind::ID || kind == TokenKind::ID16; }

    bool isTxt() const { return kind == TokenKind::Txt || kind == TokenKind::Txt16; }
  };

} // namespace lang
