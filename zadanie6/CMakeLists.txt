cmake_minimum_required(VERSION 3.27)
project(main C)

set(CMAKE_C_STANDARD 11)
add_compile_options(-Wall -Wextra -Wuninitialized -pedantic -g)

find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIR})

add_executable(main src/data.c src/main.c)
target_link_libraries(main ${CURSES_LIBRARIES})
target_include_directories(main PRIVATE include)
target_link_libraries(main -lm)

