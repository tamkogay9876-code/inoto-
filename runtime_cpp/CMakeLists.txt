cmake_minimum_required(VERSION 3.10)
project(InotoRuntime VERSION 1.0.0 LANGUAGES CXX)

# Set C++23 standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
if(MSVC)
    add_compile_options(/std:c++23 /W4)
else()
    add_compile_options(-std=c++23 -Wall -Wextra -pedantic)
endif()

# Source files
set(SOURCES
    main.cpp
    hyper_pointer.cpp
    file_loader.cpp
)

set(HEADERS
    hyper_pointer.h
    file_loader.h
)

# Create runtime executable
add_executable(inoto_runtime ${SOURCES} ${HEADERS})

# Enable testing
enable_testing()

# Add tests
add_subdirectory(tests)

# Installation
install(TARGETS inoto_runtime DESTINATION bin)
install(FILES ${HEADERS} DESTINATION include/inoto/runtime)