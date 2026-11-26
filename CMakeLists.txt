cmake_minimum_required(VERSION 4.0)
project(atlas)
add_executable(atlas)
target_sources(atlas
    PRIVATE
        src/atlas.cpp
        src/token.cpp
        src/parser.cpp
)

find_package(ctre CONFIG REQUIRED)

target_link_libraries(atlas
    PRIVATE
        ctre::ctre
)

target_include_directories(atlas
    PRIVATE 
        include
)

target_compile_options(atlas
    PRIVATE
        -Wall
        -Wextra
)

set_property(TARGET atlas PROPERTY CXX_STANDARD 23)
set_property(TARGET atlas PROPERTY CXX_STANDARD_REQUIRED ON)
