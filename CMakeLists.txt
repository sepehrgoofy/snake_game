cmake_minimum_required(VERSION 4.1)
project(snake_game C)

set(CMAKE_C_STANDARD 11)

find_package(Curses REQUIRED)

add_executable(snake_game main.c)

target_link_libraries(snake_game PRIVATE ${CURSES_LIBRARIES})
target_include_directories(snake_game PRIVATE ${CURSES_INCLUDE_DIRS})
