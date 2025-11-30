cmake_minimum_required(VERSION 3.10)
project(RenderEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find X11
find_package(X11 REQUIRED)
find_library(XFT_LIBRARY Xft)
find_package(PkgConfig REQUIRED)
pkg_check_modules(FONTCONFIG REQUIRED fontconfig)

# Add executable
add_executable(RenderEngine main.cpp)
target_include_directories(RenderEngine PRIVATE ${X11_INCLUDE_DIR} ${FONTCONFIG_INCLUDE_DIRS})
target_link_libraries(RenderEngine PRIVATE ${X11_LIBRARIES} Xft ${FONTCONFIG_LIBRARIES} Xrender)

# Add a convenient "run" target
add_custom_target(run
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target RenderEngine
    COMMAND ${CMAKE_BINARY_DIR}/RenderEngine
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)
