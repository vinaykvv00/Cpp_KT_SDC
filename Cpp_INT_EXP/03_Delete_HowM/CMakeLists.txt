cmake_minimum_required(VERSION 3.10)
project(03_Delete_HowM)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_VERBOSE_MAKEFILE ON)   # show the real compiler commands

add_executable(main main.cpp)                    # the cookie simulation
add_executable(cookie_experiment cookie_experiment.cpp)  # the live proof
