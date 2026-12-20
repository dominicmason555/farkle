cmake_minimum_required(VERSION 3.20)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(farkle)

################################################################################
# Farkle engine library
################################################################################

add_library(farkle STATIC)

# Hopefully portable to ancient embedded platforms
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

################################################################################
# Farkle CLI
################################################################################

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

target_compile_options(
    farkle_cli
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)


################################################################################
# Tests for Farkle engine library using Catch2
################################################################################

include(FetchContent)

fetchcontent_declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
)

fetchcontent_makeavailable(Catch2)

add_executable(
    test_farkle
    engine/test_farkle.cpp
)

set_property(TARGET test_farkle PROPERTY CXX_STANDARD 23)

target_link_libraries(
    test_farkle
    PRIVATE
        farkle
        Catch2::Catch2WithMain
)

target_compile_options(
    test_farkle
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)
