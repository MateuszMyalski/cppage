cmake_minimum_required(VERSION 3.28)
project(cppage)

add_executable(cppage src/main.cpp)

target_compile_options(cppage PUBLIC
    -Werror
    -Wall
    -std=c++23
)
