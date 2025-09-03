cmake_minimum_required(VERSION 3.28)

project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PNG REQUIRED)

function(add_target NAME FILE)
    add_executable(${NAME} ${FILE})

    target_link_libraries(${NAME} PRIVATE ${PNG_LIBRARY})
    target_include_directories(${NAME} PRIVATE geometry reader rendering ${PNG_INCLUDE_DIRS})
endfunction()

add_target(raytracer render_examples.cpp)
add_target(raytracer_custom render_custom.cpp)
