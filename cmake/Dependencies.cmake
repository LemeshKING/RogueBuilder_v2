set(RB_EXTERNAL_DIR "${PROJECT_SOURCE_DIR}/external")

set(RB_REQUIRED_EXTERNAL_LIBRARIES
	SDL3
	glm
	nlohmann_json
	spdlog
	glad
	stb
)

foreach(LIBRARY ${RB_REQUIRED_EXTERNAL_LIBRARIES})
	if(NOT IS_DIRECTORY "${RB_EXTERNAL_DIR}/${LIBRARY}")
		message(FATAL_ERROR
			"Missing external library: ${LIBRARY}\n"
			"Expected directory ${RB_EXTERNAL_DIR}/${LIBRARY}\n"
			"Initialize Git submodules before configuring the project."
		)
		
	endif()
	
endforeach()

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)

set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)

set(SDL_DISABLE_INSTALL ON CACHE BOOL "" FORCE)
set(SDL_DISABLE_INSTALL_DOCS ON CACHE BOOL "" FORCE)

add_subdirectory(
	"${RB_EXTERNAL_DIR}/SDL3"
	"${CMAKE_BINARY_DIR}/_deps/SDL3"
	EXCLUDE_FROM_ALL
)

set(GLM_BUILD_LIBRARY OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_INSTALL OFF CACHE BOOL "" FORCE)

add_subdirectory(
    "${RB_EXTERNAL_DIR}/glm"
    "${CMAKE_BINARY_DIR}/_deps/glm"
    EXCLUDE_FROM_ALL
)

# --------------------------------------------------
# nlohmann/json
# --------------------------------------------------

set(JSON_BuildTests OFF CACHE BOOL "" FORCE)
set(JSON_Install OFF CACHE BOOL "" FORCE)

add_subdirectory(
    "${RB_EXTERNAL_DIR}/nlohmann_json"
    "${CMAKE_BINARY_DIR}/_deps/nlohmann_json"
    EXCLUDE_FROM_ALL
)

# --------------------------------------------------
# spdlog
# --------------------------------------------------

set(SPDLOG_BUILD_SHARED OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SPDLOG_INSTALL OFF CACHE BOOL "" FORCE)

add_subdirectory(
    "${RB_EXTERNAL_DIR}/spdlog"
    "${CMAKE_BINARY_DIR}/_deps/spdlog"
    EXCLUDE_FROM_ALL
)

# --------------------------------------------------
# glad 2
# OpenGL 3.3 Core
# --------------------------------------------------

set(
    GLAD_SOURCES_DIR
    "${RB_EXTERNAL_DIR}/glad"
    CACHE PATH
    "Directory containing glad generator sources"
    FORCE
)

set(
    RB_PYTHON_EXECUTABLE
    ""
    CACHE FILEPATH
    "Python interpreter used by GLAD"
)

if(RB_PYTHON_EXECUTABLE)

    if(NOT EXISTS "${RB_PYTHON_EXECUTABLE}")
        message(FATAL_ERROR
            "Python executable not found:\n"
            "${RB_PYTHON_EXECUTABLE}"
        )
    endif()

    set(
        Python_EXECUTABLE
        "${RB_PYTHON_EXECUTABLE}"
        CACHE FILEPATH
        "Python interpreter"
        FORCE
    )

endif()

find_package(Python COMPONENTS Interpreter REQUIRED)

# GLAD also uses the legacy FindPythonInterp module.
# Pass the same interpreter to it.
set(
    PYTHON_EXECUTABLE
    "${Python_EXECUTABLE}"
    CACHE FILEPATH
    "Python interpreter for GLAD"
    FORCE
)

message(STATUS "Python executable: ${Python_EXECUTABLE}")

find_package(Python COMPONENTS Interpreter REQUIRED)

add_subdirectory(
    "${RB_EXTERNAL_DIR}/glad/cmake"
    "${CMAKE_BINARY_DIR}/_deps/glad-cmake"
    EXCLUDE_FROM_ALL
)

glad_add_library(
    glad_gl_core_33
    STATIC
    REPRODUCIBLE
    API gl:core=3.3
)

# --------------------------------------------------
# stb
# Header-only source collection
# --------------------------------------------------

add_library(RogueBuilderStb INTERFACE)

add_library(
    RogueBuilder::Stb
    ALIAS RogueBuilderStb
)

target_include_directories(
    RogueBuilderStb
    SYSTEM
    INTERFACE
    "${RB_EXTERNAL_DIR}/stb"
)
