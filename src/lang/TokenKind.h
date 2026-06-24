//
// Created by pompei on 2026-06-24.
//

#pragma once
#include <cstdint>

namespace lang {

  enum class TokenKind : std::uint8_t {
    // name             memory layout

    // Идентификатор - начинается с буквы и не содержит пробелов
    ID,   // [kind][POSITION][NN]
    ID16, // [kind][POSITION][NNNN]

    // Число - начинается с цифры и не содержит пробелов. Может содержать + и - сразу после латинской буквы E (большой или малой)
    Number, // [kind][POSITION][NN]

    // Перенос строки
    NL, //  [kind][POSITION]

    // Всё, что начинается на Op нужно брать из массива OPERATORS.
    // Длина оператора в исходнике восстанавливается по OPERATORS_REVERSE (см. marker_len).
    OpPlus,        // [kind][POSITION]   +
    OpPlusPlus,    // [kind][POSITION]   ++
    OpMinus,       // [kind][POSITION]   -
    OpMinusMinus,  // [kind][POSITION]   --
    OpLessOrEq,    // [kind][POSITION]   <=
    OpLess,        // [kind][POSITION]   <
    OpGreaterOrEq, // [kind][POSITION]   >=
    OpGreater,     // [kind][POSITION]   >
    OpDivide,      // [kind][POSITION]   /
    OpMul,         // [kind][POSITION]   *
    OpEq,          // [kind][POSITION]   =
    OpEqEq,        // [kind][POSITION]   ==
    OpColon,       // [kind][POSITION]   :
    OpSemicolon,   // [kind][POSITION]   ;
    OpColonEq,     // [kind][POSITION]   :=
    OpComma,       // [kind][POSITION]   ,
    OpSpaceShip,   // [kind][POSITION]   <=>
    OpAnd,         // [kind][POSITION]   AND
    OpOr,          // [kind][POSITION]   OR
    OpXor,         // [kind][POSITION]   XOR
    OpNot,         // [kind][POSITION]   NOT
    OpNotEq,       // [kind][POSITION]   !=
    OpDiamond,     // [kind][POSITION]   <>
    OpDot,         // [kind][POSITION]   .
    OpDot2,        // [kind][POSITION]   ..
    OpDot3,        // [kind][POSITION]   ...

    // круглые скобки
    LParenthesis, // [kind][POSITION][PositionClose]
    RParenthesis, // [kind][POSITION]

    // фигурные скобки
    LBrace, // [kind][POSITION][PositionClose]
    RBrace, // [kind][POSITION]

    // Левая скобка - их нужно смотреть в константе TokenConstants.h -> OPEN_IDS
    LID, // [kind][POSITION][PositionClose][NN]
    // Правая скобка - она такая же, как и левая, но заканчивается почерком (_)
    // Например unit закрывается unit_, а if закрывается if_
    RID, // [kind][POSITION][NN]

    // Комментарий однострочный начинающийся с \\ и заканчиваеться переносом строки
    CommentOne,   // [kind][POSITION][NN]
    CommentOne16, // [kind][POSITION][NNNN]

    // Многострочный комментарий начинается с \* и заканчиваеться с *\.
    CommentMul,   // [kind][POSITION][NN]
    CommentMul16, // [kind][POSITION][NNNN]

    // Ниже указываются текстовые константы. В них могут быть подстановки, поэтому их много разных типов.
    // Текстовые константы указываются в квадратных скобках, например `[текст]`,
    // В них могут быть подстановки, например `[текст1 { выражение } текст2]` - тут есть открывающая текст конструкция, и закрывающая.
    // Внутри не обязательно одно выражение - их может быть несколько, например: `[т1 { в1 } т2 { в2 } т3]`.
    // У токена `[т1 {` должна быть внутри ссылка на `} т3]`

    // открывающая текстовая константа `[текст{` - для неё должна существовать парная `}текст]`
    TxtOpen,   // [kind][POSITION][PositionClose][NN]
    TxtOpen16, // [kind][POSITION][PositionClose][NNNN]

    // внутренняя текстовая константа `}текст{`
    TxtInner,   // [kind][POSITION][NN]
    TxtInner16, // [kind][POSITION][NNNN]

    // закрывающая текстовая константа `}текст]`
    TxtClose,   // [kind][POSITION][NN]
    TxtClose16, // [kind][POSITION][NNNN]

    // цельная текстовая константа `[текст]`
    Txt,   // [kind][POSITION][NN]
    Txt16, // [kind][POSITION][NNNN]
  };

  // Где NN            - один байт определяющий размер в байтах токена, который нужно брать из исходного текста с помощью POSITION
  //     NNNN          - два байта определяющих размер в байтах токена, который нужно брать из исходного текста с помощью POSITION
  //     kind          - один байт - значение этого enum-а
  //     POSITION      - четыре байта - смещения от начала текста источника данного токена
  //     PositionClose - четыре байта - смещение закрывающего токена в массиве токенов
  //     <Const>16     - то же самое, что и <Const>, но длиннее 256 байт.

  static_assert(sizeof(TokenKind) == 1);

} // namespace lang
