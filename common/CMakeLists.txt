file(GLOB_RECURSE 
    SOURCES 
    CONFIGURE_DEPENDS 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")

add_library(common STATIC ${SOURCES})

target_compile_options(common PRIVATE
    -Wall
    -Wextra
    -Wpedantic)

target_link_libraries(common PRIVATE glfw glad)

target_include_directories(common PUBLIC 
    "${CMAKE_CURRENT_SOURCE_DIR}/include")
