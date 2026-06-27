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

    // позиции переноса строк, для того, чтобы быстро вычислять колонку и позицию в строки по позиции в файле
    std::vector<uint32_t> lines_{};

    // диагностические сообщения
    std::vector<DiagnosticMsg> diagnostics_{};

    // Здесь хранится данные токенов с распределением указанном в перечислении TokenKind
    std::vector<std::byte> tokenBytes_{};

  public:
    explicit Tokens(const std::filesystem::path &filePath);
    Tokens() = default;

    // Создаёт Tokens прямо из строки исходного кода (главным образом для тестов).
    static Tokens fromString(std::string_view source);

    static std::unique_ptr<Tokens> ptrFromString(const std::string_view source);

    // Копирование запрещено
    Tokens(const Tokens &)            = delete;
    Tokens &operator=(const Tokens &) = delete;

    /**
     * Собирает один уровень токенов без их дочерних элементов
     * @param positionStart Начальная позиция токена в буфере
     * @param positionEnd Конечная позиция токена в буфере - это токен не возвращается. Может быть 0 - значить брать до конца
     * @return Список токенов
     */
    std::vector<TokenRef> oneLevelTokenRefList(const uint32_t positionStart, const uint32_t positionEnd);

    std::vector<TokenRef> oneLevelTokenRefChildren(const TokenRef *tokenParent);

    // Перемещение разрешено
    Tokens(Tokens &&) noexcept            = default;
    Tokens &operator=(Tokens &&) noexcept = default;

    ~Tokens() = default;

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

    /**
     * Получает текст токена из исходного файла
     * @param tokenRef Информация о расположении данных токена
     * @return Текст токена в исходном файле
     */
    std::string extractTokenText(const TokenRef &tokenRef) const;

    // для тестов
    [[nodiscard]] std::vector<std::byte> tokenBytes() const { return tokenBytes_; }

    // диагностические сообщения (для тестов и отображения пользователю)
    [[nodiscard]] std::vector<DiagnosticMsg> &diagnostics() { return diagnostics_; }

    /**
     * По смещению в исходном тексте возвращает 1-based номер строки и колонку.
     * Быстро (бинарный поиск) за счёт заранее заполненного lines_.
     */
    struct LineCol
    {
      uint32_t line;   // номер строки, начиная с 1
      uint32_t column; // номер колонки, начиная с 1
    };

    [[nodiscard]] LineCol lineColByPosition(uint32_t position) const;

  private:
    // Заполняет lines_ позициями переносов строк в codeBytes_.
    void indexLines();

    // Формирует фрагмент исходника с подчёркиванием места (использует lines_).
    [[nodiscard]] std::string formatSpan(uint32_t position, uint32_t length, std::string_view note) const;
  };

} // namespace lang
