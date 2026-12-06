cmake_minimum_required(VERSION 4.3)
project(gol C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
)
FetchContent_MakeAvailable(raylib)

add_executable(gol main.c)
target_include_directories(gol PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(gol PRIVATE raylib)

if(UNIX AND NOT APPLE)
    target_link_libraries(gol PRIVATE X11 m pthread dl)
elseif(APPLE)
    target_link_libraries(gol PRIVATE "-framework Cocoa" "-framework IOKit" "-framework CoreVideo" "-framework OpenGL")
elseif(WIN32)
    target_link_libraries(gol PRIVATE winmm gdi32 opengl32)
endif()
