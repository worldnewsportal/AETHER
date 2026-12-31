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

if(EMSCRIPTEN)
  # The same AETHER compiler sources are compiled to WebAssembly. The browser
  # calls the real CLI entry point through Emscripten's virtual filesystem.
  target_link_options(aether PRIVATE
    "-sFORCE_FILESYSTEM=1"
    "-sEXPORTED_RUNTIME_METHODS=['callMain','FS']"
    "-sMODULARIZE=1"
    "-sEXPORT_NAME=createAetherModule"
    "-sEXIT_RUNTIME=0"
    "-sALLOW_MEMORY_GROWTH=1"
    "-sENVIRONMENT=web,worker"
  )
endif()

enable_testing()
add_test(NAME lexer_smoke COMMAND aether lex ${CMAKE_CURRENT_SOURCE_DIR}/examples/hello.ae)
add_test(NAME parser_smoke COMMAND aether parse ${CMAKE_CURRENT_SOURCE_DIR}/examples/hello.ae)
add_test(NAME semantic_smoke COMMAND aether check ${CMAKE_CURRENT_SOURCE_DIR}/examples/hello.ae)
add_test(NAME semantic_rejects_unknown_name COMMAND aether check ${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/unknown_name.ae)
set_tests_properties(semantic_rejects_unknown_name PROPERTIES WILL_FAIL TRUE)
add_test(NAME ir_smoke COMMAND aether ir ${CMAKE_CURRENT_SOURCE_DIR}/examples/hello.ae)

if(NOT EMSCRIPTEN)
  add_executable(aether_lexer_tests
    tests/lexer_test.cpp
    src/lexer.cpp
  )
  target_include_directories(aether_lexer_tests PRIVATE src)
  if(MSVC)
    target_compile_options(aether_lexer_tests PRIVATE /W4 /permissive-)
  else()
    target_compile_options(aether_lexer_tests PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
  endif()
  add_test(NAME lexer_unit COMMAND aether_lexer_tests)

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
endif()
