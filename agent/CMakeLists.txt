cmake_minimum_required(VERSION 3.16)

project(CANScopeAgent LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(zlog CONFIG REQUIRED)
add_executable(canscope-agent
    src/main.c
    src/can_capture.c
    src/can_frame.c
)

target_include_directories(canscope-agent PRIVATE include)

target_compile_options(canscope-agent PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_link_libraries(canscope-agent PRIVATE zlog::zlog)
# SocketCAN is exposed by the Linux kernel headers; no separate CAN
# library is required for the planned raw-socket capture implementation.
