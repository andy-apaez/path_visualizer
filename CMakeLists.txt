cmake_minimum_required(VERSION 3.10)
project(PathfindingVisualizer)

set(CMAKE_CXX_STANDARD 17)


find_package(SFML COMPONENTS graphics window system REQUIRED)

add_executable(PathfindingVisualizer
    main.cpp
    Grid.cpp
    Algorithms.cpp
)

target_link_libraries(PathfindingVisualizer sfml-graphics sfml-window sfml-system)
