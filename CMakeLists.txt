cmake_minimum_required(VERSION 4.3)
project(class_activity_turns C)

set(CMAKE_C_STANDARD 11)

include_directories(include)

add_executable(class_activity_turns
        include/game.h
        include/storage.h
        include/ui.h
        src/game.c
        src/main.c
        src/storage.c
        src/ui.c)
