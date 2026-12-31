cmake_minimum_required(VERSION 3.20)
project(AETHER VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(aether
    src/main.cpp
    src/lexer.cpp
)
target_include_directories(aether PRIVATE src)
if(MSVC)
    target_compile_options(aether PRIVATE /W4 /permissive-)
else()
    target_compile_options(aether PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

enable_testing()
add_test(NAME lexer_smoke
    COMMAND aether lex ${CMAKE_CURRENT_SOURCE_DIR}/examples/hello.ae
)
