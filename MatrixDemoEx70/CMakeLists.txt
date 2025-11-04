cmake_minimum_required(VERSION 3.16)
project(MatrixTest CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Executable target
add_executable(matrix_test
    src/main.cpp
)

# Public headers under include/
target_include_directories(matrix_test PRIVATE include)

# Warnings and optimization
if (MSVC)
    target_compile_options(matrix_test PRIVATE /W4 /permissive-)
else()
    target_compile_options(matrix_test PRIVATE -Wall -Wextra -Wpedantic -O2)
endif()
