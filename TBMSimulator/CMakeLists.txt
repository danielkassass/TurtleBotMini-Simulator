cmake_minimum_required(VERSION 3.16)
project(TurtleBot C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)


if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wshadow
    )
endif()


include_directories(headers)


add_executable(TurtleBotSimulator
        solution/main.c
        solution/fileReading.c
        solution/turtleCode.c
        solution/outputLogic.c
        solution/sequenceLogic.c
)
