cmake_minimum_required(VERSION 3.16)
project(Cache LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Cache src/memory_controller.cpp src/plru.cpp src/cache.cpp src/ram.cpp src/main.cpp)

target_include_directories(Cache PRIVATE ${CMAKE_SOURCE_DIR}/include)