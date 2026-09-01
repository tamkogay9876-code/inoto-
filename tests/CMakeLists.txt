cmake_minimum_required(VERSION 3.10)
project(InotoTests)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find the compiler library
set(COMPILER_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../compiler)
add_subdirectory(${COMPILER_DIR} compiler_build)

# Test executables
add_executable(test_lexer test_lexer.cpp)
target_link_libraries(test_lexer inotoc)

add_executable(test_parser test_parser.cpp)
target_link_libraries(test_parser inotoc)

add_executable(test_codegen test_codegen.cpp)
target_link_libraries(test_codegen inotoc)

# Enable testing
enable_testing()

# Add tests
add_test(NAME LexerTest COMMAND test_lexer)
add_test(NAME ParserTest COMMAND test_parser)
add_test(NAME CodeGenTest COMMAND test_codegen)