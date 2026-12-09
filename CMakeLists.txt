cmake_minimum_required(VERSION 3.19)
project(RogueBuilder_v2 VERSION 0.1.0 DESCRIPTION "RogueBuilder Game Engine" LANGUAGES C CXX)
set(CMAKE_CXX_STANDART 20)
set(CMAKE_CXX_STANDART_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_C_STANDART 11)
set(CMAKE_C_STANDART_REQUIRED ON)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/ProjectOptions.cmake)
include(cmake/CompilerOptions.cmake)

find_package(OpenGL REQUIRED)

if(RB_BUILD_EDITOR)
    find_package(Qt6 6.5 REQUIRED COMPONENTS
        Core
        Gui
        Widgets
        OpenGL
        OpenGLWidgets
        Concurrent
    )

qt_standard_project_setup()
endif()

include(cmake/Dependencies.cmake)

add_subdirectory(src)

message(STATUS "----------------------------------------")
message(STATUS "RogueBuilder ${PROJECT_VERSION}")
message(STATUS "----------------------------------------")
message(STATUS "Editor: ${RB_BUILD_EDITOR}")
message(STATUS "Runtime: ${RB_BUILD_RUNTIME}")
message(STATUS "Tools: ${RB_BUILD_TOOLS}")
message(STATUS "----------------------------------------")

