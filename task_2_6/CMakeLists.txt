cmake_minimum_required(VERSION 3.20)
project(task_2_6 C)

set(CMAKE_C_STANDARD 11)

list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")

find_package(SDL2 REQUIRED)

# Ищем библиотеки напрямую в Homebrew
find_library(SDL2_IMAGE_LIB NAMES SDL2_image PATHS /opt/homebrew/lib REQUIRED)
find_library(SDL2_TTF_LIB NAMES SDL2_ttf PATHS /opt/homebrew/lib REQUIRED)

include_directories(
        task_2_6
        ${SDL2_INCLUDE_DIRS}
        /opt/homebrew/include/SDL2
)

add_executable(task_2_6
        task_2_6/canvas.c
        task_2_6/constants.h
        task_2_6/draw.c
        task_2_6/functions.h
        task_2_6/interaction_w_user.c
        task_2_6/logic.c
        task_2_6/main.c
        task_2_6/parsing.c
        task_2_6/types.h
)

target_link_libraries(task_2_6
        ${SDL2_LIBRARIES}
        ${SDL2_IMAGE_LIB}
        ${SDL2_TTF_LIB}
)
