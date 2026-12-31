# Canonical implementation source list shared by desktop, web and Android builds.
# Add every compiler implementation translation unit here so platform builds stay aligned.
set(AETHER_COMPILER_SOURCES
  "${CMAKE_CURRENT_LIST_DIR}/../src/lexer.cpp"
  "${CMAKE_CURRENT_LIST_DIR}/../src/parser.cpp"
  "${CMAKE_CURRENT_LIST_DIR}/../src/semantic.cpp"
  "${CMAKE_CURRENT_LIST_DIR}/../src/ir.cpp"
  "${CMAKE_CURRENT_LIST_DIR}/../src/types.cpp"
  "${CMAKE_CURRENT_LIST_DIR}/../src/hir.cpp"
)
