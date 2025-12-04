cmake_minimum_required(VERSION 3.10)
project(Library C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Werror")

file(GLOB SOURCES "*.c")

add_executable(Library ${SOURCES})
