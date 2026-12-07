cmake_minimum_required(VERSION 3.26)
project(Day2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON) # Fail configuration if the compiler lacks C++23
set(CMAKE_CXX_EXTENSIONS OFF)       # Use strict -std=c++23 instead of -std=gnu++23


add_executable(Day2 main.cpp
        task1.cpp
        task1.hpp
        task2.cpp
        task2.hpp)
add_custom_target(copy_asset
        COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_SOURCE_DIR}/payload.txt $<TARGET_FILE_DIR:Day2>)
add_dependencies(Day2 copy_asset)