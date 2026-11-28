cmake_minimum_required(VERSION 3.24)
project(nanostack LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(NANOSTACK_BUILD_TESTS "Build C++ unit tests" ON)
option(NANOSTACK_ENABLE_ASAN "Enable AddressSanitizer and UBSan" OFF)
option(NANOSTACK_NATIVE_ARCH "Enable -march=native" ON)

find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
endif()

add_library(nanostack_core SHARED src/ops.cpp)
target_include_directories(nanostack_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(NANOSTACK_NATIVE_ARCH)
    target_compile_options(nanostack_core PRIVATE -march=native)
endif()

if(NANOSTACK_ENABLE_ASAN)
    target_compile_options(nanostack_core PUBLIC -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(nanostack_core PUBLIC -fsanitize=address,undefined)
endif()

if(NANOSTACK_BUILD_TESTS)
    find_package(GTest REQUIRED)
    enable_testing()

    add_executable(test_ops tests/cpp/test_ops.cpp)
    target_link_libraries(test_ops PRIVATE nanostack_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(test_ops)
endif()
# 2. Python Extension via nanobind
option(NANOSTACK_BUILD_PYTHON "Build Python extension module" ON)
if(NANOSTACK_BUILD_PYTHON)
    find_package(Python 3.10 COMPONENTS Interpreter Development.Module REQUIRED)

    execute_process(
        COMMAND "${Python_EXECUTABLE}" -m nanobind --cmake_dir
        OUTPUT_STRIP_TRAILING_WHITESPACE
        OUTPUT_VARIABLE nanobind_ROOT
    )
    find_package(nanobind CONFIG REQUIRED)

    nanobind_add_module(_nanostack_ext src/bindings.cpp)
    target_link_libraries(_nanostack_ext PRIVATE nanostack_core)
    set_target_properties(_nanostack_ext PROPERTIES INSTALL_RPATH "$ORIGIN")

    install(TARGETS nanostack_core _nanostack_ext LIBRARY DESTINATION nanostack)
endif()
