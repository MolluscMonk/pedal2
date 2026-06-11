cmake_minimum_required(VERSION 3.20)
project(RailsEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

# Collect source files
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Add GLAD
list(APPEND SOURCES "libs/glad/src/glad.c")

add_executable(RailsEngine ${SOURCES})

target_include_directories(RailsEngine PRIVATE
    include
    libs/glad/include
)

target_link_libraries(RailsEngine PRIVATE
    OpenGL::GL
    glfw
)