cmake_minimum_required(VERSION 3.25)

project(infoip LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(${CMAKE_PROJECT_NAME}
    src/main.cpp
    src/network/network.cpp
    src/utils/display.cpp
)

target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
)

target_link_options(${CMAKE_PROJECT_NAME} PRIVATE
    -fuse-ld=lld
)
