cmake_minimum_required(VERSION 4.2)
project(pear)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_language(ASM)

find_package(ICU REQUIRED COMPONENTS uc i18n io data)

include(cmake/EmbedResources.cmake)

add_executable(pear src/main.cpp
    src/lang/Tokens.cpp
    src/lang/Tokens.h
    src/lang/DiagnosticMsg.h
    src/lang/TokenRef.cpp
    src/lang/TokenRef.h
    src/lang/TokenKind.h
    src/lang/TokenConstants.h
    src/lang/DiagnosticMsg.cpp)

target_link_libraries(pear PRIVATE ICU::uc ICU::i18n ICU::io ICU::data)
target_include_directories(pear PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

embed_resources(pear "${CMAKE_CURRENT_SOURCE_DIR}/resources")
