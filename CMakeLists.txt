cmake_minimum_required(VERSION 3.20)
project(AutoDiff LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(AD_BUILD_EXAMPLES "Build example executables" ON)
option(AD_BUILD_TESTS "Build unit tests" OFF)

# --- Библиотека ---
file(GLOB_RECURSE AD_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/AutoDiff/src/*.cpp"
)

add_library(ad_core STATIC ${AD_SOURCES})
add_library(ad::core ALIAS ad_core)

target_include_directories(ad_core
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/AutoDiff/include"
)

if(MSVC)
    target_compile_options(ad_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(ad_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

# --- Примеры ---
if(AD_BUILD_EXAMPLES)
    add_executable(ad_examples
        ad_examples/main.cpp
        ad_examples/01_basic_grad.cpp
        ad_examples/02_higher_order_sin.cpp
        ad_examples/03_pinn_heat_residual.cpp
    )
    target_include_directories(ad_examples PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/ad_examples")
    target_link_libraries(ad_examples PRIVATE ad::core)
endif()
