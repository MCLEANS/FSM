add_library(fsm STATIC
    fsm.cpp
)

target_include_directories(fsm
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# FSM depends on dispatcher
target_link_libraries(fsm
    PUBLIC
        event_dispatcher
)

target_compile_features(fsm
    PUBLIC cxx_std_14
)
