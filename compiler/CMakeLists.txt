cmake_minimum_required(VERSION 3.10)
project(InotoCompiler VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler flags
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Source files
set(SOURCES
    main.cpp
    token.cpp
    lexer.cpp
    ast.cpp
    parser.cpp
    codegen.cpp
    fileformat.cpp
)

set(HEADERS
    token.h
    lexer.h
    ast.h
    parser.h
    codegen.h
    fileformat.h
)

# Create executable
add_executable(inotoc ${SOURCES} ${HEADERS})

# Enable testing
enable_testing()

# Add test directory
if(EXISTS "${CMAKE_SOURCE_DIR}/tests")
    add_subdirectory(tests)
endif()

# Installation
install(TARGETS inotoc DESTINATION bin)
install(FILES ${HEADERS} DESTINATION include/inoto)