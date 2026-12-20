cmake_minimum_required(VERSION 3.20)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(farkle)

add_library(farkle STATIC)

# Portable to ancient embedded platforms
set_property(TARGET farkle PROPERTY CXX_STANDARD 11)

target_sources(
    farkle

    PRIVATE
        engine/farkle.cpp

    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            engine
        FILES
            engine/farkle.hpp
)

target_compile_options(
    farkle
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)

add_executable(farkle_cli)

set_property(TARGET farkle PROPERTY CXX_STANDARD 23)

target_sources(
    farkle_cli

    PRIVATE
        cli/cli_farkle.cpp
)

target_link_libraries(
    farkle_cli

    PRIVATE
        farkle
)

include(FetchContent)

fetchcontent_declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
)

fetchcontent_makeavailable(Catch2)

add_executable(
    engines
    engine/test_farkle.cpp
)

set_property(TARGET engines PROPERTY CXX_STANDARD 23)

target_link_libraries(
    engines
    PRIVATE
        farkle
        Catch2::Catch2WithMain
)
