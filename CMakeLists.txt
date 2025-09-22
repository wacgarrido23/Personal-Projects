cmake_minimum_required(VERSION 3.14)
project(HelloSFML)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")

set(SOURCE_FILES src/main.cpp
        src/Tile.cpp
        src/Board.h
        src/Board.cpp
        src/main.cpp
        src/GUI.h
        src/GUI.cpp
        src/MineCounter.h
        src/MineCounter.cpp
        src/Random.cpp
        src/Sprite.h
        src/Sprite.cpp
        src/TextureManager.h
        src/TextureManager.cpp
        src/TextureManager.cpp)
add_executable(HelloSFML ${SOURCE_FILES})
include_directories(cmake-build-debug/files)

find_package(SFML 2.5 COMPONENTS system window graphics network audio REQUIRED)
include_directories(${SFML_INCLUDE_DIRS})
target_link_libraries(HelloSFML sfml-system sfml-window sfml-graphics sfml-audio sfml-network)