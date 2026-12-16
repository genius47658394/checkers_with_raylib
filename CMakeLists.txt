cmake_minimum_required(VERSION 3.16)
project(checkers_with_raylib C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(RAYLIB_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/raylib-6.2_win64_mingw-w64"
        CACHE PATH "Path to the raylib installation")
find_path(RAYLIB_INCLUDE_DIR raylib.h
        HINTS "${RAYLIB_ROOT}/include"
        NO_DEFAULT_PATH)
find_library(RAYLIB_LIBRARY raylib
        HINTS "${RAYLIB_ROOT}/lib"
        NO_DEFAULT_PATH)

if(NOT RAYLIB_INCLUDE_DIR OR NOT RAYLIB_LIBRARY)
    message(FATAL_ERROR
            "Could not find raylib. Set RAYLIB_ROOT to the raylib installation directory.")
endif()

add_executable(checkers_with_raylib main.c)
target_include_directories(checkers_with_raylib PRIVATE "${RAYLIB_INCLUDE_DIR}")
target_link_libraries(checkers_with_raylib PRIVATE
        "${RAYLIB_LIBRARY}"
        opengl32
        gdi32
        winmm)
