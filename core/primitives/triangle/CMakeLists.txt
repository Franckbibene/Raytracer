add_library(primitive_triangle SHARED Triangle.cpp)

target_include_directories(primitive_triangle
    PUBLIC
        ${CMAKE_SOURCE_DIR}/common/includes
        ${CMAKE_SOURCE_DIR}/common/includes/interfaces
)

target_link_libraries(primitive_triangle PRIVATE common)
