add_library(primitive_sphere SHARED Sphere.cpp)

target_include_directories(primitive_sphere
    PUBLIC
        ${CMAKE_SOURCE_DIR}/common/includes
        ${CMAKE_SOURCE_DIR}/common/includes/interfaces
)

target_link_libraries(primitive_sphere PRIVATE common)
