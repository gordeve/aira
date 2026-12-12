cmake_minimum_required(VERSION 3.14)
project(DynamicArray LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(DynamicArray
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
)

target_include_directories(DynamicArray PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(array_tests
    tests/test_array.cpp
)

target_include_directories(array_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(array_tests PRIVATE
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(array_tests)