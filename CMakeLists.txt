cmake_minimum_required(VERSION 3.14)
project(ultimate_sqrt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


find_package(GTest REQUIRED)


add_executable(test_ultimate_sqrt test_ultimate_sqrt.cpp)


target_include_directories(test_ultimate_sqrt PRIVATE .)


target_link_libraries(test_ultimate_sqrt GTest::gtest)