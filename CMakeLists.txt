cmake_minimum_required(VERSION 3.16)
project(fsm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(dispatcher)
add_subdirectory(state_machine)
add_subdirectory(test_controller)

add_executable(fsm_app
    main.cpp
)

target_link_libraries(fsm_app
    PRIVATE
        test_controller
)
