cmake_minimum_required(VERSION 3.25)
option(ROBOT_STM32 "Build Day 01 for STM32F411RE" OFF)
if(ROBOT_STM32)
    project(STM32Robot LANGUAGES C CXX ASM)
else()
    project(STM32Robot LANGUAGES C CXX)
endif()

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(robot_logic INTERFACE)
target_include_directories(robot_logic INTERFACE "${PROJECT_SOURCE_DIR}/src")
# Register each learner-written portable module here, then link it through robot_logic.
target_sources(robot_logic INTERFACE
    "${PROJECT_SOURCE_DIR}/src/motor/motor.c")

if(ROBOT_STM32)
    add_subdirectory(firmware)
else()
    include(CTest)
    if(BUILD_TESTING)
        add_subdirectory(tests/unit)
    endif()
endif()
