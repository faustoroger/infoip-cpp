cmake_minimum_required(VERSION 3.25)

project(infoip LANGUAGES CXX)

# PROJECT CONFIGURATION

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# DEPENDENCIES

find_package(CURL REQUIRED)

FetchContent_Declare(
  nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.12.0)

FetchContent_MakeAvailable(nlohmann_json)

FetchContent_Declare(
    CLI11
    GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
    GIT_TAG cbd58a3696887b34c70949aef21a71735a0c2ad5
)

FetchContent_MakeAvailable(CLI11)

# EXECUTABLE

add_executable(
  ${CMAKE_PROJECT_NAME}
  src/main.cpp
  src/network/network.cpp
  src/external_ip/external_ip.cpp
  src/utils/display.cpp
  src/json/json_export.cpp
  src/cli/cli.cpp
)

target_link_libraries(
    ${CMAKE_PROJECT_NAME}
    PRIVATE
    CURL::libcurl
    nlohmann_json::nlohmann_json
    CLI11::CLI11
)

target_include_directories(
    ${CMAKE_PROJECT_NAME}
    PRIVATE
    ${PROJECT_SOURCE_DIR}/src
)

target_compile_options(
    ${CMAKE_PROJECT_NAME}
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
)
