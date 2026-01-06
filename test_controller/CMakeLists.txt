add_library(test_controller STATIC
    test_controller.cpp
)

target_include_directories(test_controller
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(test_controller
    PUBLIC
        fsm
)

target_compile_features(test_controller
    PUBLIC cxx_std_14
)
