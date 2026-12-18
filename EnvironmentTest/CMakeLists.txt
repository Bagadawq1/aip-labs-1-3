cmake_minimum_required(VERSION 3.10)
project(EnvironmentTest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(EnvironmentTest src/main.cpp)
if(MSVC)
    target_compile_options(EnvironmentTest PRIVATE /utf-8 /Zc:__cplusplus)
endif()

include(CTest)
add_test(NAME EnvironmentTest COMMAND EnvironmentTest)
set_tests_properties(EnvironmentTest PROPERTIES
    PASS_REGULAR_EXPRESSION "EnvironmentTest OK")
