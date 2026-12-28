cmake_minimum_required(VERSION 3.25)
project(
    cpprust_forge2d
    VERSION 0.1.0
    DESCRIPTION "A lightweight 2D game engine"
    LANGUAGES C CXX
)

# ------------------------------------------------------------
# GLOBAL PROJECT CONFIGURATION
# ------------------------------------------------------------

# Useful for IDEs, clangd, etc.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Don't silently fall back to compiler-specific GNU extensions.
set(CMAKE_CXX_EXTENSIONS OFF)

# Put executables in one predictable location.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/bin"
)

# Static libraries, such as libforge2d.a.
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/lib"
)

# Shared libraries, when you eventually have any.
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY
   "${CMAKE_BINARY_DIR}/lib"
)

# ------------------------------------------------------------
# OPTIONS
# ------------------------------------------------------------

# The games and examples are only built by default when Forge2D is the
# top-level project, not when it is added with FetchContent/add_subdirectory.

option(
    FORGE2D_BUILD_PLATFORMER
    "Build the platformer"
    ${PROJECT_IS_TOP_LEVEL}
)

option(
    FORGE2D_BUILD_SHMUP
    "Build the shoot em' up"
    ${PROJECT_IS_TOP_LEVEL}
)

option(
    FORGE2D_BUILD_PONG
    "Build pong"
    ${PROJECT_IS_TOP_LEVEL}
)

option(
    FORGE2D_BUILD_EXAMPLES
    "Build Forge2D examples"
    ${PROJECT_IS_TOP_LEVEL}
)

option(
    FORGE2D_BUILD_TESTS
    "Build Forge2D tests"
    OFF
)

# ------------------------------------------------------------
# DEPENDENCIES
# ------------------------------------------------------------

include(cmake/dependencies.cmake)
include(cmake/rust.cmake)
include(cmake/Forge2DHelpers.cmake)

# ------------------------------------------------------------
# ENGINE
# ------------------------------------------------------------

add_subdirectory(engine)

# ------------------------------------------------------------
# GAMES
# ------------------------------------------------------------

if(FORGE2D_BUILD_PLATFORMER)
    add_subdirectory(games/platformer)
endif()

if (FORGE2D_BUILD_SHMUP)
    add_subdirectory(games/shmup)
endif()

if (FORGE2D_BUILD_PONG)
    add_subdirectory(games/pong)
endif()

# ------------------------------------------------------------
# EXAMPLES
# ------------------------------------------------------------

if(FORGE2D_BUILD_EXAMPLES)
    add_subdirectory(examples/sandbox)
endif()

# ------------------------------------------------------------
# TESTS
# ------------------------------------------------------------

if(FORGE2D_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
