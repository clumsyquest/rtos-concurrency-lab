cmake_minimum_required(VERSION 3.20.0)

find_package(zephyr)

project(test)


target_sources(app PRIVATE test_priority_inversion.c)

target_include_directories(app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../common)
