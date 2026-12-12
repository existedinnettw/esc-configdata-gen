cmake_minimum_required(VERSION 4.5)
project(esc-configdata-gen CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(argparse REQUIRED)
find_package(reflectcpp REQUIRED CONFIG)

add_library(esc-configdata src/esc-configdata.cpp)
target_sources(esc-configdata PUBLIC
    FILE_SET esc_configdata_modules TYPE CXX_MODULES FILES src/esc-configdata.cppm
)
add_library(util src/util.cpp)
target_sources(util PUBLIC
    FILE_SET util_modules TYPE CXX_MODULES FILES src/util.cppm
)
# keep reflect-cpp PRIVATE here: its headers dominate compile time
add_library(config-toml src/config-toml.cpp)
target_sources(config-toml PUBLIC
    FILE_SET config_toml_modules TYPE CXX_MODULES FILES src/config-toml.cppm
)
target_link_libraries(config-toml PUBLIC esc-configdata
                                  PRIVATE reflectcpp::reflectcpp)

# keep argparse PRIVATE here, same reason as reflect-cpp
add_library(cli src/cli.cpp)
target_sources(cli PUBLIC
    FILE_SET cli_modules TYPE CXX_MODULES FILES src/cli.cppm
)
target_link_libraries(cli PRIVATE argparse::argparse)

add_executable(esc-configdata-gen src/main.cpp)

target_link_libraries(
    esc-configdata-gen PRIVATE cli config-toml esc-configdata util)

if (NOT BUILD_TESTING STREQUAL OFF)
    enable_testing()
    add_subdirectory(tests)
endif ()

install(
    TARGETS esc-configdata-gen
    DESTINATION "."
    RUNTIME DESTINATION bin
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib)
