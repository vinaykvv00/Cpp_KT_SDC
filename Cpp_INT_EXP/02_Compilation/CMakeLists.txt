cmake_minimum_required(VERSION 3.10)
project(02_Compilation_Demo)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Show all commands being executed (great for learning what happens behind the scenes)
set(CMAKE_VERBOSE_MAKEFILE ON)

# ---------------------------------------------------------------------------
# Main executable
# ---------------------------------------------------------------------------
add_executable(hello main.cpp)

# ---------------------------------------------------------------------------
# Demo: build a STATIC library and link it
# ---------------------------------------------------------------------------
add_library(mylib STATIC lib.cpp)          # produces libmylib.a
add_executable(hello_static main_lib.cpp)
target_link_libraries(hello_static PRIVATE mylib)

# ---------------------------------------------------------------------------
# Demo: build a SHARED (dynamic) library and link it
# ---------------------------------------------------------------------------
add_library(mylibso SHARED lib.cpp)        # produces libmylibso.so
add_executable(hello_dynamic main_lib.cpp)
target_link_libraries(hello_dynamic PRIVATE mylibso)

# ---------------------------------------------------------------------------
# Convenience targets to inspect intermediate stages
# ---------------------------------------------------------------------------
add_custom_target(prepocessor_only
    COMMAND ${CMAKE_CXX_COMPILER} -E main.cpp -o main.i
    COMMAND ${CMAKE_CXX_COMPILER} -E main_lib.cpp -o main_lib.i
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Running PREPROCESSOR only (generates .i files)"
)

add_custom_target(assembly_only
    COMMAND ${CMAKE_CXX_COMPILER} -S main.cpp -o main.s
    COMMAND ${CMAKE_CXX_COMPILER} -S main_lib.cpp -o main_lib.s
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Running COMPILER only (generates .s assembly files)"
)

add_custom_target(object_only
    COMMAND ${CMAKE_CXX_COMPILER} -c main.cpp -o main.o
    COMMAND ${CMAKE_CXX_COMPILER} -c main_lib.cpp -o main_lib.o
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Running ASSEMBLER only (generates .o object files)"
)
