cmake_minimum_required(VERSION 3.19)
project(pi)

set(CMAKE_CXX_STANDARD 11)

add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")

include_directories(./)

file(GLOB_RECURSE SOURCES "ast/*.cpp" "json/*.cpp" "lexer/*.cpp" "object/*.cpp" "parser/*.cpp" "evaluator/*.cpp" "token/*.cpp" "code/*.cpp" "compiler/*.cpp" "vm/*.cpp")

add_executable(token ${SOURCES} token.cpp)
add_executable(ast ${SOURCES} ast.cpp)
add_executable(eval ${SOURCES} eval.cpp)
add_executable(eval_repl ${SOURCES} eval_repl.cpp)
add_executable(compiler ${SOURCES} compiler.cpp)
add_executable(vm ${SOURCES} vm.cpp)
add_executable(vm_repl ${SOURCES} vm_repl.cpp)

