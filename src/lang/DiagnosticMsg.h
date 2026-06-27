//
// Created by pompei on 2026-06-24.
//

#pragma once
#include <string>
#include <unordered_map>
#include <vector>

namespace lang {

  enum class DiagnosticMsgCode {

    // Открывающий токен так и не был закрыт до конца файла.
    UNCLOSED_TOKEN,

    // Закрывающий токен встретился без соответствующего открывающего.
    UNMATCHED_CLOSER,

    // Нарушена парность: открывающий токен закрыт не тем закрывающим.
    MISMATCHED_PAIR,

    // Длина токена не помещается в 16 бит - токен обрезан.
    TOKEN_TOO_LONG,

    // Неожиданный символ в исходном тексте.
    UNEXPECTED_CHAR,

    // Многострочный комментарий не закрыт (нет `*\`).
    UNTERMINATED_COMMENT,

    // Текстовая константа не закрыта (нет `]`).
    UNTERMINATED_TEXT,

    // TODO нужно заменить эту константу другими - конеретными
    __TMP__,
  };

  enum class DiagnosticMsgSeverity {
    ERROR,
    WARNING,
    INFO,
  };

  struct DiagnosticMsg
  {
    DiagnosticMsgSeverity severity;

    // Код ошибки - каждая ошибка должна иметь свой уникальный код.
    DiagnosticMsgCode code;

    // Сообщение об ошибке. В ней могут содержаться параметры в фигурных скобках, например {TOKEN}
    // В этом случае в msg_params должно быть это значение. При отображении пользователю нужно делать эти подстановки
    std::string msg;

    // Параметры из сообщения
    std::unordered_map<std::string, std::string> msg_params;

    // Строки указывающие место ошибки, например
    // line 18| some code with ERROR PLACE in the program
    //                         ^^^^^^^^^^^
    // Тут также могут быть ещё какие-то пояснения.
    std::vector<std::string> lines;

    /**
     * Печатает данное сообщение
     */
    friend std::ostream &operator<<(std::ostream &out, const DiagnosticMsg &msg);
  };

} // namespace lang
