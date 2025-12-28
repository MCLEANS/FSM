add_library(event_dispatcher STATIC
    event_dispatcher.cpp
)

# Export headers to dependents
target_include_directories(event_dispatcher PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)


