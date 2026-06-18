cmake_minimum_required(VERSION 4.2)
project(vector C)

set(CMAKE_C_STANDARD 23)

add_executable(vector main.c
        mem.h
        mem.c
        vector.c
        vector.h)
