cmake_minimum_required(VERSION 4.2.3)

project(GameProject)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_subdirectory(third-party)
add_subdirectory(common)
add_subdirectory(apps)
