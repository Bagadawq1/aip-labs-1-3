cmake_minimum_required(VERSION 3.20)
project(AipLabs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
foreach(lab IN ITEMS EnvironmentTest BasicUT Benchmark)
    add_subdirectory(${lab})
endforeach()
