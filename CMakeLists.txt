cmake_minimum_required(VERSION 3.25)
project(course2_lab2 VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(course2_lab2 ip_filter.cpp)
target_compile_features(course2_lab2 PRIVATE cxx_std_20)
set_target_properties(course2_lab2 PROPERTIES CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(course2_lab2 PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(MINGW)
    target_link_options(course2_lab2 PRIVATE -static)
endif()
