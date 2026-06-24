//
// Created by pompei on 2026-06-24.
//

#pragma once
#include "DiagnosticMsg.h"
#include "TokenRef.h"

#include <filesystem>
#include <format>
#include <vector>

namespace lang {

  /**
   * Содержит исходный код модуля, и парсит его на токены.
   */
  class Tokens
  {
    // Здесь храниться исходный код модуля
    std::vector<std::byte> codeBytes_{};

    // диагностические сообщения
    std::vector<DiagnosticMsg> diagnostics_{};

    // Здесь хранится данные токенов с распределением указанном в перечислении TokenKind
    std::vector<std::byte> tokenBytes_{};

  public:
    explicit Tokens(const std::filesystem::path &filePath);

    /**
     * Формирует поле tokenBytes_ из codeBytes_ - разбивает исходный текст по токену.
     *
     * Формат генерируемого массива разбит на токены, и формат каждого токена определяеться понстантой TokenKind
     */
void tokenize();

    /**
     * По указанному смещению из массива токенов формирует структуру токена
     * @param position Смещение токена в байтах в массиве this->tokenBytes_
     * @return Структура, хранящая все необходимые ссылки для получения по токену внех необходимых данных
     */
    TokenRef tokenByPosition(const uint32_t position);

    // извлекает исходный текст указанного токена
    std::string extractTokenText(const TokenRef &tokenRef);

    // для тестов
    [[nodiscard]] std::vector<std::byte> tokenBytes() const { return tokenBytes_; }
  };

} // namespace lang
