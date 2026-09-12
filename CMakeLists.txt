cmake_minimum_required(VERSION 4.3)
project(gol C)

set(CMAKE_C_STANDARD 23)

include_directories(${CMAKE_SOURCE_DIR}/include)

add_executable(gol main.c)
target_link_libraries(gol ${CMAKE_SOURCE_DIR}/lib/libraylib.a)
target_link_libraries(gol m)
target_link_libraries(gol X11)