find_package(GTest REQUIRED)
include(GoogleTest)
include_directories(${GTEST_INCLUDE_DIRS})

add_executable(unittests test_gen.cpp)
target_link_libraries(
    unittests PRIVATE GTest::gtest_main config-toml esc-configdata util)
target_compile_options(unittests PUBLIC -Wall)

gtest_discover_tests(unittests)
