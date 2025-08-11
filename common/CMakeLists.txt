file(GLOB_RECURSE SOURCES ${CMAKE_SOURCE_DIR}/common/src/*.cpp)

add_library(common STATIC ${SOURCES})

target_include_directories(common
    PUBLIC
        ${CMAKE_SOURCE_DIR}/common/includes
        ${CMAKE_SOURCE_DIR}/common/includes/interfaces
)

target_link_libraries(common PRIVATE)
