cmake_minimum_required(VERSION 3.24)
project(bouncegame LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17) 
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BUILD_SHARED_LIBS OFF)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2)
FetchContent_MakeAvailable(SFML)

add_executable(bouncegame
    main.cpp
    elements.cpp
    highscore_calc.cpp
    main_menu.cpp
    zen_mode.cpp
    standard_mode.cpp
    physics.cpp)
    
target_link_libraries(bouncegame PRIVATE SFML::Graphics)

add_custom_command(TARGET bouncegame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:bouncegame>/assets)