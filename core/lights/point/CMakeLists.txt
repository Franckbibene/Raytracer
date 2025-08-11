add_library(light_point SHARED Point.cpp)

target_include_directories(light_point
    PUBLIC
        ${CMAKE_SOURCE_DIR}/common/includes
        ${CMAKE_SOURCE_DIR}/common/includes/interfaces
)

target_link_libraries(light_point PRIVATE common)
