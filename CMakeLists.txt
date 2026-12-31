cmake_minimum_required(VERSION 3.20)
project(AETHER VERSION 0.4.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(aether
  src/main.cpp
  src/lexer.cpp
  src/parser.cpp
  src/semantic.cpp
  src/ir.cpp
)
target_include_directories(aether PRIVATE src)
if(MSVC)
  target_compile_options(aether PRIVATE /W4 /permissive-)
else()
  target_compile_options(aether PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

enable_testing()
add_test(NAME lexer_smoke COMMAND aether lex ${CMAKE_CURRENT_SOURCE_DIR}/examples/hello.ae)
add_test(NAME parser_smoke COMMAND aether parse ${CMAKE_CURRENT_SOURCE_DIR}/examples/hello.ae)
add_test(NAME semantic_smoke COMMAND aether check ${CMAKE_CURRENT_SOURCE_DIR}/examples/hello.ae)
add_test(NAME semantic_rejects_unknown_name COMMAND aether check ${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/unknown_name.ae)
set_tests_properties(semantic_rejects_unknown_name PROPERTIES WILL_FAIL TRUE)
add_test(NAME ir_smoke COMMAND aether ir ${CMAKE_CURRENT_SOURCE_DIR}/examples/hello.ae)

add_executable(aether_ir_verifier_tests
  tests/ir_verifier_test.cpp
  src/ir.cpp
  src/parser.cpp
)
target_include_directories(aether_ir_verifier_tests PRIVATE src)
if(MSVC)
  target_compile_options(aether_ir_verifier_tests PRIVATE /W4 /permissive-)
else()
  target_compile_options(aether_ir_verifier_tests PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()
add_test(NAME ir_verifier_unit COMMAND aether_ir_verifier_tests)
