cmake_minimum_required(VERSION 3.10)
project(RayCylinderIntersection)

set(CMAKE_CXX_STANDARD 17)


include(FetchContent)

FetchContent_Declare(
  glfw
  GIT_REPOSITORY https://github.com/glfw/glfw.git
  GIT_TAG 3.3.6
)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(glfw)

FetchContent_Declare(
  glad
  GIT_REPOSITORY https://github.com/Dav1dde/glad.git
  GIT_TAG v0.1.36
)

set(GLAD_API gl=3.3 CACHE STRING "" FORCE)

FetchContent_MakeAvailable(glad)

# Add executable
add_executable(ray_cylinder_demo
    src/main.cpp
    src/shader.cpp
    src/geometry.cpp
    src/ray_cylinder.cpp
    src/camera.cpp
)

# Link libraries
target_link_libraries(ray_cylinder_demo
    glfw
    glad
)

# Include directories
target_include_directories(ray_cylinder_demo PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${GLAD_INCLUDE_DIR}
    D:/gitclones/Hazel/Hazel/vendor/glm
)
