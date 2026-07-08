cmake_minimum_required(VERSION 3.10)
project(PongGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SFML package
find_package(SFML 2.5 COMPONENTS graphics window system network audio REQUIRED)

# Add executable
add_executable(pong main.cpp)

# Link SFML libraries
target_link_libraries(pong sfml-graphics sfml-window sfml-system sfml-network sfml-audio)
