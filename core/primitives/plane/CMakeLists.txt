add_library(primitive_plane SHARED Plane.cpp)

target_include_directories(primitive_plane
    PUBLIC
        ${CMAKE_SOURCE_DIR}/common/includes
        ${CMAKE_SOURCE_DIR}/common/includes/interfaces
)

target_link_libraries(primitive_plane PRIVATE common)
