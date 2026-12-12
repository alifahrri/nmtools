cmake_minimum_required(VERSION 3.13)
project(numeric-tests-utl)

option(NMTOOLS_UTL_TEST_ALL "test all utl modules" ON)

add_executable(${PROJECT_NAME} tests.cpp
    src/array.cpp
    src/maybe.cpp
    src/either.cpp
    src/vector.cpp
    src/clipped_integer.cpp
    src/algorithm.cpp
    src/expected.cpp
    src/fmath.cpp
    src/numeric_limits.cpp
    src/classify.cpp
    src/bit.cpp
    src/flat_map.cpp
    src/format.cpp
    src/power.cpp
    src/remez.cpp
    src/poly.cpp
    src/queue.cpp
    src/stack.cpp
    src/static_map.cpp
    src/static_queue.cpp
    src/small_vector.cpp
    src/static_vector.cpp
    src/static_stack.cpp
    src/static_string.cpp
    src/string.cpp
    src/string_cast.cpp
    src/tuple.cpp
    src/variant.cpp

    src/constant_map.cpp
)
add_test(
    NAME ${PROJECT_NAME}
    COMMAND ${PROJECT_NAME}
)

target_compile_options(
    ${PROJECT_NAME} PRIVATE
    -std=c++17
)

target_compile_options(${PROJECT_NAME} PRIVATE
    -ftemplate-backtrace-limit=0
)

if (NMTOOLS_CODE_COVERAGE)
    target_link_libraries(numeric-tests-utl PRIVATE coverage_config)
endif (NMTOOLS_CODE_COVERAGE)

if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(STATUS "Clang compiler detected.")
    message(STATUS "Clang version: ${CMAKE_CXX_COMPILER_VERSION}")
    # probably related to gcc / libstdc++ used
    ## TODO: findout clang & libc combination that is problematic
    if ("${CMAKE_CXX_COMPILER_VERSION}" VERSION_LESS "20.0")
        target_compile_options(${PROJECT_NAME} PRIVATE
            -fno-rtti
        )
    endif()
elseif ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
    message(STATUS "Detected GCC version: ${CMAKE_CXX_COMPILER_VERSION}")
    # known to not work without -fno-rtti on gcc 12, 
    # known to work without -fno-rtti on gcc 14.2
    if (CMAKE_CXX_COMPILER_VERSION VERSION_LESS 14.2.0)
        target_compile_options(${PROJECT_NAME} PRIVATE
            -fno-rtti
        )
    endif()
endif()