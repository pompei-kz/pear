cmake_minimum_required(VERSION 4.2)
project(pear)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_language(ASM)
enable_testing()

find_package(ICU REQUIRED COMPONENTS uc i18n io data)
find_package(GTest REQUIRED)

include(cmake/EmbedResources.cmake)

# Библиотека языка (токенайзер и т.п.). Работа с Unicode идёт через ICU,
# поэтому ICU линкуется PUBLIC - и приложение, и тесты получают её транзитивно.
add_library(pear_lang STATIC
    src/lang/Tokens.cpp
    src/lang/Tokens.h
    src/lang/DiagnosticMsg.h
    src/lang/DiagnosticMsg.cpp
    src/lang/TokenRef.cpp
    src/lang/TokenRef.h
    src/lang/TokenKind.h
    src/lang/TokenConstants.h
    src/lang/Lexer.cpp
    src/lang/Lexer.h)
target_include_directories(pear_lang PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(pear_lang PUBLIC ICU::uc ICU::i18n ICU::io ICU::data)

add_executable(pear src/main.cpp
    src/lang/Lexer.cpp
    src/lang/Lexer.h)

target_link_libraries(pear PRIVATE pear_lang ICU::uc ICU::i18n ICU::io ICU::data)
target_include_directories(pear PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

embed_resources(pear "${CMAKE_CURRENT_SOURCE_DIR}/resources")

# --- Тесты (Google Test) ---
include(GoogleTest)

add_executable(pear_tests
    src_test/lang/TokensTest.cpp
    src/lang/Lexer.cpp
    src/lang/Lexer.h
    src_test/lang/Tok.cpp
    src_test/lang/Tok.h
    src_test/lang/LexerTest.cpp)
target_link_libraries(pear_tests PRIVATE pear_lang GTest::gtest GTest::gtest_main)

gtest_discover_tests(pear_tests)
