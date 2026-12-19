cmake_minimum_required(VERSION 3.17)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)

project(farkle)

add_library(farkle STATIC)

target_sources(
    farkle

    PRIVATE
        src/farkle.cpp

    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            src
        FILES
            src/farkle.hpp
)

target_compile_options(
    farkle
    PRIVATE
    -Wall
    -Wextra
    -Werror
)

add_executable(farkle_cli)

target_sources(
    farkle_cli

    PRIVATE
        test/cli_farkle.cpp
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
    tests
    test/test_farkle.cpp
)

target_link_libraries(
    tests
    PRIVATE
        farkle
        Catch2::Catch2WithMain
)
