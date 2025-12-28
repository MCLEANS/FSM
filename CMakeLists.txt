cmake_minimum_required(VERSION 3.16)

project(fsm_app LANGUAGES CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Create executable
add_executable(fsm_app
    main.cpp
    fsm.cpp
)

# Include current directory for headers
target_include_directories(fsm_app
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# Enable warnings
target_compile_options(fsm_app
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)
