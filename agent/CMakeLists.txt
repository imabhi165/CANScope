cmake_minimum_required(VERSION 3.16)

project(canscope_agent
    VERSION 0.1.0
    DESCRIPTION "CANScope Linux SocketCAN capture agent"
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(canscope-agent
    src/main.c
    src/can_capture.c
)

target_include_directories(canscope-agent
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(canscope-agent
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

# SocketCAN is exposed by the Linux kernel headers; no separate CAN
# library is required for the planned raw-socket capture implementation.
