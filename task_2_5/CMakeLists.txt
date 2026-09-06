cmake_minimum_required(VERSION 4.3)
project(task_2_5 C)

set(CMAKE_C_STANDARD 11)

include_directories(task_2_5)

add_executable(task_2_5
        task_2_5/errors.c
        task_2_5/header.h
        task_2_5/main.c
        task_2_5/resource.h)
