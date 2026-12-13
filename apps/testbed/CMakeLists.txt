file(GLOB_RECURSE 
    SOURCES 
    CONFIGURE_DEPENDS 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")

add_executable(testbed ${SOURCES})

target_compile_options(testbed PRIVATE
    -Wall
    -Wextra
    -Wpedantic)

target_link_libraries(testbed PRIVATE common)
