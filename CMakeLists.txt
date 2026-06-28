cmake_minimum_required(VERSION 4.2)
project(pear)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_language(ASM)
enable_testing()

find_package(ICU REQUIRED COMPONENTS uc i18n io data)
find_package(GTest REQUIRED)
find_package(nlohmann_json REQUIRED)

include(cmake/EmbedResources.cmake)

# Исходники языка (токенайзер, лексер, AST). Единый список используют и приложение,
# и тесты — чтобы они не расходились. Работа с Unicode идёт через ICU.
set(LANG_SOURCES
        src/lang/Tokens.cpp
        src/lang/Tokens.h
        src/lang/DiagnosticMsg.h
        src/lang/DiagnosticMsg.cpp
        src/lang/TokenRef.cpp
        src/lang/TokenRef.h
        src/lang/TokenKind.h
        src/lang/TokenConstants.h
        src/lang/Lexer.cpp
        src/lang/Lexer.h
        src/lang/ast/block/Block.h
        src/lang/ast/block/Block.cpp
        src/lang/ast/FileAst.cpp
        src/lang/ast/FileAst.h
        src/util/utils.cpp
        src/util/utils.h
        src/lang/ast/block/BlockUnit.cpp
        src/lang/ast/block/BlockUnit.h
        src/lang/ast/block/BlockAct.cpp
        src/lang/ast/block/BlockAct.h
        src/lang/lexer/LexerAct.cpp
        src/lang/lexer/LexerAct.h
        src/lang/ast/block/act/ActArg.cpp
        src/lang/ast/block/act/ActArg.h
        src/lang/ast/expr/Expr.h
        src/lang/lexer/LexerExpr.cpp
        src/lang/lexer/LexerExpr.h
        src/lang/ast/expr/ExprThisUnit.h
        src/lang/ast/expr/ExprThisUnit.cpp
        src/lang/ast/block/cmd/BlockCmd.cpp
        src/lang/ast/block/cmd/BlockCmd.h
        src/lang/ast/block/cmd/BlockCmdList.cpp
        src/lang/ast/block/cmd/BlockCmdList.h
        src/lang/ast/block/cmd/BlockCmdNative.cpp
        src/lang/ast/block/cmd/BlockCmdNative.h
        src/lang/lexer/LexerCmd.cpp
        src/lang/lexer/LexerCmd.h
        src/lang/lexer/LexerText.cpp
        src/lang/lexer/LexerText.h
)

add_executable(pear src/main.cpp ${LANG_SOURCES}
)

target_link_libraries(pear PRIVATE ICU::uc ICU::i18n ICU::io ICU::data)
target_include_directories(pear PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(pear PRIVATE nlohmann_json::nlohmann_json)

embed_resources(pear "${CMAKE_CURRENT_SOURCE_DIR}/resources")

# --- Тесты (Google Test) ---
include(GoogleTest)

add_executable(pear_tests
        ${LANG_SOURCES}
        src_test/lang/TokensTest.cpp
        src_test/lang/Tok.cpp
        src_test/lang/Tok.h
        src_test/lang/LexerTest.cpp
)
target_link_libraries(pear_tests PRIVATE GTest::gtest GTest::gtest_main ICU::uc ICU::i18n ICU::io ICU::data)
target_include_directories(pear_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(pear_tests PRIVATE nlohmann_json::nlohmann_json)

gtest_discover_tests(pear_tests)
