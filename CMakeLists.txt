cmake_minimum_required(VERSION 3.16)

project(fsm_app LANGUAGES CXX)

# Enforce C++14 globally (safe for embedded & Zephyr-style projects)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add submodules
add_subdirectory(dispatcher)
add_subdirectory(state_machine)

# Main application
add_executable(fsm_app
    main.cpp
)

# Link submodules
target_link_libraries(fsm_app PUBLIC
    event_dispatcher
    fsm
)
