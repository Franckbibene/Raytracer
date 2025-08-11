add_library(primitive_cone SHARED Cone.cpp)

target_include_directories(primitive_cone
    PUBLIC
        ${CMAKE_SOURCE_DIR}/common/includes
        ${CMAKE_SOURCE_DIR}/common/includes/interfaces
)

target_link_libraries(primitive_cone PRIVATE common)
