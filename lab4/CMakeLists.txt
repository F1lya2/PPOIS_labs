cmake_minimum_required(VERSION 3.16)
project(Lab4Variant14 LANGUAGES CXX)

option(LAB4_COVERAGE "Instrument code for GNU gcov" OFF)
option(LAB4_SANITIZE "Use address and undefined behavior sanitizers" OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

if(LAB4_COVERAGE)
    if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        message(FATAL_ERROR "Coverage requires GCC and its matching gcov")
    endif()
    add_compile_options(-O0 -g --coverage)
    add_link_options(--coverage)
endif()

if(LAB4_SANITIZE)
    add_compile_options(-g -fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

add_library(lab4_core
    src/Console.cpp
    src/Flight.cpp
)
target_include_directories(lab4_core PUBLIC include)

add_executable(lab4 main.cpp)
target_link_libraries(lab4 PRIVATE lab4_core)

include(CTest)
if(BUILD_TESTING)
    foreach(suite IN ITEMS Sorting Graph Console)
        string(TOLOWER "${suite}" suite_name)
        add_executable("test_${suite_name}" "tests/${suite}Tests.cpp")
        target_link_libraries("test_${suite_name}" PRIVATE lab4_core)
        add_test(NAME "unit.${suite_name}" COMMAND "test_${suite_name}")
    endforeach()

    find_package(Python3 3.8 REQUIRED COMPONENTS Interpreter)
    add_test(NAME integration.cli COMMAND "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/smoke_cli.py" "$<TARGET_FILE:lab4>")
endif()
