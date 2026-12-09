cmake_minimum_required(VERSION 3.31)
project(noodling C)

set(CMAKE_C_STANDARD 11)

add_executable(noodling main.c
        main.h
        nvic.c
        nvic.h
        stm32f446xx.h)
