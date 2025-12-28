add_library(fsm STATIC
    fsm.cpp
)

# Export headers to dependents
target_include_directories(fsm PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
