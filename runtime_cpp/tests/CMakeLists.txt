cmake_minimum_required(VERSION 3.10)
project(InotoRuntimeTests)

# Set C++23 standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Test executable
add_executable(test_hyper_pointer test_hyper_pointer.cpp)

# Link with runtime library
target_link_libraries(test_hyper_pointer inoto_runtime)

# Enable testing
enable_testing()

# Add test
add_test(NAME HyperPointerTest COMMAND test_hyper_pointer)