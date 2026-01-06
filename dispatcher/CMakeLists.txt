add_library(event_dispatcher STATIC
    event_dispatcher.cpp
)

target_include_directories(event_dispatcher
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(event_dispatcher
    PUBLIC cxx_std_14
)
