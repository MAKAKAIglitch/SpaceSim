cmake_minimum_required(VERSION 3.21)

project(SpaceSim
    VERSION 0.0.2
    DESCRIPTION "Open-source space simulation sandbox"
    LANGUAGES C CXX
)

option(SPACESIM_BUILD_TESTS "Build SpaceSim tests" ON)

include(FetchContent)

# SDL3 is pinned to a stable release. Build only the subsystems currently used
# by the application shell; keep the dependency static and source-based.
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_INSTALL OFF CACHE BOOL "" FORCE)
set(SDL_AUDIO OFF CACHE BOOL "" FORCE)
set(SDL_GPU OFF CACHE BOOL "" FORCE)
set(SDL_RENDER OFF CACHE BOOL "" FORCE)
set(SDL_OPENGL OFF CACHE BOOL "" FORCE)
set(SDL_OPENGLES OFF CACHE BOOL "" FORCE)
set(SDL_VULKAN OFF CACHE BOOL "" FORCE)
set(SDL_CAMERA OFF CACHE BOOL "" FORCE)
set(SDL_HAPTIC OFF CACHE BOOL "" FORCE)
set(SDL_SENSOR OFF CACHE BOOL "" FORCE)
set(SDL_DIALOG OFF CACHE BOOL "" FORCE)
set(SDL_TRAY OFF CACHE BOOL "" FORCE)
set(SDL_JOYSTICK OFF CACHE BOOL "" FORCE)
set(SDL_HIDAPI OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL3
    URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-3.4.22.tar.gz
    URL_HASH SHA256=60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427
)
FetchContent_MakeAvailable(SDL3)

add_library(spacesim_core
    src/core/version.cpp
    src/core/logger.cpp
    src/core/settings.cpp
)

target_include_directories(spacesim_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(spacesim_core PUBLIC cxx_std_20)
set_target_properties(spacesim_core PROPERTIES CXX_EXTENSIONS OFF)

add_library(spacesim_platform
    src/platform/window.cpp
    src/platform/input.cpp
)

target_include_directories(spacesim_platform
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_link_libraries(spacesim_platform
    PUBLIC
        spacesim_core
        SDL3::SDL3-static
)
target_compile_features(spacesim_platform PUBLIC cxx_std_20)
set_target_properties(spacesim_platform PROPERTIES CXX_EXTENSIONS OFF)

add_executable(spacesim
    src/app/main.cpp
    src/app/application.cpp
)
target_link_libraries(spacesim PRIVATE spacesim_platform)
target_compile_features(spacesim PRIVATE cxx_std_20)
set_target_properties(spacesim PROPERTIES CXX_EXTENSIONS OFF)

function(spacesim_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive-)
    else()
        target_compile_options(${target} PRIVATE
            -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow
        )
    endif()
endfunction()

spacesim_enable_warnings(spacesim_core)
spacesim_enable_warnings(spacesim_platform)
spacesim_enable_warnings(spacesim)

if(SPACESIM_BUILD_TESTS)
    enable_testing()

    add_executable(spacesim_test_version tests/test_version.cpp)
    target_link_libraries(spacesim_test_version PRIVATE spacesim_core)

    add_executable(spacesim_test_input
        tests/test_input.cpp
        src/platform/input.cpp
    )
    target_link_libraries(spacesim_test_input PRIVATE spacesim_core)

    add_executable(spacesim_test_settings tests/test_settings.cpp)
    target_link_libraries(spacesim_test_settings PRIVATE spacesim_core)

    foreach(test_target IN ITEMS
        spacesim_test_version
        spacesim_test_input
        spacesim_test_settings
    )
        target_compile_features(${test_target} PRIVATE cxx_std_20)
        set_target_properties(${test_target} PROPERTIES CXX_EXTENSIONS OFF)
        spacesim_enable_warnings(${test_target})
    endforeach()

    add_test(NAME spacesim.version COMMAND spacesim_test_version)
    add_test(NAME spacesim.input COMMAND spacesim_test_input)
    add_test(NAME spacesim.settings COMMAND spacesim_test_settings)
endif()
