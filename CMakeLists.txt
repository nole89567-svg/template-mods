cmake_minimum_required(VERSION 3.21)
project(AutoDeco)

set(CMAKE_CXX_STANDARD 20)
add_library(${PROJECT_NAME} SHARED main.cpp)
target_link_libraries(${PROJECT_NAME} Geode::GeodeLoader)

setup_geode_mod(${PROJECT_NAME})