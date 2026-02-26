cmake_minimum_required(VERSION 4.2)
project(argparser VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(argparser main.cpp)

target_compile_options(argparser PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)

if (${CMAKE_SYSTEM} MATCHES "Windows" AND ${CMAKE_CXX_COMPILER_ID} MATCHES "GNU")
    target_link_libraries(argparser PRIVATE stdc++exp)
endif()
