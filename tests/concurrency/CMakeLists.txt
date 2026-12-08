cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(concurrency_tests)

target_sources(app PRIVATE
		src/main.c
		../../apps/test/test_priority_inversion.c)
target_include_directories(app PRIVATE ${CMAKE_SOURCE_DIR}/../../common)
target_include_directories(app PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../apps/test
)
