file(GLOB_RECURSE 
    SOURCES 
    CONFIGURE_DEPENDS 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")

add_library(glad STATIC ${SOURCES})

target_include_directories(glad PUBLIC 
    "${CMAKE_CURRENT_SOURCE_DIR}/include")
