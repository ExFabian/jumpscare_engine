cmake_minimum_required(VERSION 3.26)
project(main C CXX)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/..")
set(CMAKE_CXX_FLAGS "-Wall -static")

# This assumes the SDL source is available in vendored/SDL
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
add_subdirectory(vendored/SDL_image EXCLUDE_FROM_ALL)
add_subdirectory(vendored/SDL_mixer EXCLUDE_FROM_ALL)

#find_package(SDL3 REQUIRED)
#find_package(SDL3_image REQUIRED)

add_executable(main)

target_sources(main
PRIVATE
    src/main.cpp
    src/Jumpscare.cpp
)

target_link_libraries(main SDL3::SDL3 SDL3_image::SDL3_image SDL3_mixer::SDL3_mixer)