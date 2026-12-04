cmake_minimum_required(VERSION 3.21)

project(SpaceSim
    VERSION 0.0.1
    DESCRIPTION "Open-source space simulation sandbox"
    LANGUAGES CXX
)

option(SPACESIM_BUILD_TESTS "Build SpaceSim tests" ON)

add_library(spacesim_core
    src/core/version.cpp
)

target_include_directories(spacesim_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(spacesim_core PUBLIC cxx_std_20)
set_target_properties(spacesim_core PROPERTIES
    CXX_EXTENSIONS OFF
)

add_executable(spacesim
    src/app/main.cpp
)

target_link_libraries(spacesim PRIVATE spacesim_core)
target_compile_features(spacesim PRIVATE cxx_std_20)
set_target_properties(spacesim PROPERTIES
    CXX_EXTENSIONS OFF
)

if(MSVC)
    target_compile_options(spacesim_core PRIVATE /W4 /permissive-)
    target_compile_options(spacesim PRIVATE /W4 /permissive-)
else()
    target_compile_options(spacesim_core PRIVATE
        -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow
    )
    target_compile_options(spacesim PRIVATE
        -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow
    )
endif()

if(SPACESIM_BUILD_TESTS)
    enable_testing()

    add_executable(spacesim_tests
        tests/test_version.cpp
    )
    target_link_libraries(spacesim_tests PRIVATE spacesim_core)
    target_compile_features(spacesim_tests PRIVATE cxx_std_20)
    set_target_properties(spacesim_tests PROPERTIES
        CXX_EXTENSIONS OFF
    )

    if(MSVC)
        target_compile_options(spacesim_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(spacesim_tests PRIVATE
            -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow
        )
    endif()

    add_test(NAME spacesim.version COMMAND spacesim_tests)
endif()
