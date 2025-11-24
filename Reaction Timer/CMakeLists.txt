cmake_minimum_required(VERSION 3.18.4)

# Project name and version
project(HelloEmbedded VERSION 1.0)

# C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED True)

# Compiler flags
add_compile_options(-Wall -Werror -Wextra)

# Include directories
include_directories(.)

# Add executable
add_executable(HelloEmbedded
    main.c
    game.c
    gpio_led.c
    joystick.c
    utils.c
)

