cmake_minimum_required(VERSION 3.10)

project(ProjektManager C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED True)
set(CMAKE_C_FLAGS_DEBUG "-g -O0")

include_directories(include)

file(GLOB SOURCES "src/*.c")

if (CMAKE_C_COMPILER_ID STREQUAL "GNU")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_executable(projekt_manager ${SOURCES})
