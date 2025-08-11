add_library(light_directional SHARED Directional.cpp)

target_include_directories(light_directional
    PUBLIC
        ${CMAKE_SOURCE_DIR}/common/includes
        ${CMAKE_SOURCE_DIR}/common/includes/interfaces
)

target_link_libraries(light_directional PRIVATE common)
