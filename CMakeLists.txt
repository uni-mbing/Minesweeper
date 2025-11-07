# Concurring versions of libraries exist therefor run cmake configure with -DCMAKE_PREFIX_PATH=/usr

cmake_minimum_required(VERSION 3.10)

project(Minesweeper_C++)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(ROOT_DIR ${CMAKE_SOURCE_DIR})
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${ROOT_DIR}/build/bin)

find_package(spdlog REQUIRED)
find_package(SDL2 REQUIRED)
find_package(fmt REQUIRED)
# Finde pkg-config
find_package(PkgConfig REQUIRED)
find_package(SFML 2.5 REQUIRED COMPONENTS graphics window system)


#include_directories(${SDL2_INCLUDE_DIRS})
include_directories(${ROOT_DIR}/include ${SDL2_TTF_INCLUDE_DIRS})

add_subdirectory(${ROOT_DIR}/src)