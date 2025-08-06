# Minimum required CMake version. CMake 3.20 or newer is generally good for C++20 support.
# CLion's bundled CMake is typically modern enough.
cmake_minimum_required(VERSION 3.20)

project(TheKnightsTour LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 COMPONENTS Widgets REQUIRED)
qt_standard_project_setup()

add_executable(TheKnightsTour
        main.cpp
        TheKnightsTour.cpp
        BoardWidget.cpp
)

target_link_libraries(TheKnightsTour PRIVATE Qt6::Widgets)

# Specify where CMake should look for header files within your project.
# This is crucial for your .cpp files to find your .h files (like main.cpp finding KnightsTour.h).
# ${CMAKE_SOURCE_DIR} points to the root directory where your CMakeLists.txt is located.
# PRIVATE means these include directories are only for building TheKnightsTour target itself,
# not for other targets that might link against it (if this were a library).
target_include_directories(TheKnightsTour PRIVATE
        ${CMAKE_SOURCE_DIR}
        # If you had a dedicated 'include' folder, you might add:
        # ${CMAKE_SOURCE_DIR}/include
)
