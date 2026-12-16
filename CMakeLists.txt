cmake_minimum_required(VERSION 3.26)

project(study LANGUAGES CXX)

include(FetchContent)

set(BUILD_SHARED_LIBS OFF)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
)

FetchContent_MakeAvailable(SFML)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.9b
)

FetchContent_MakeAvailable(imgui)

set(IMGUI_DIR ${imgui_SOURCE_DIR})

set(IMGUI_SFML_FIND_SFML OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    imgui-sfml
    GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
    GIT_TAG master
)

FetchContent_MakeAvailable(imgui-sfml)

add_executable(study
    main.cpp
    NPC.cpp
    Evil.cpp
    Paladin.cpp
    Player.cpp
    Warrior.cpp
    Wizard.cpp
    CharacterFactory.cpp 
    GameEvents.cpp
    GameLog.cpp
    GameStatistics.cpp
)

target_compile_features(study PRIVATE cxx_std_17)

target_link_libraries(study PRIVATE
    ImGui-SFML::ImGui-SFML
)

if(MSVC)
    target_compile_options(study PRIVATE
        /source-charset:utf-8
        /execution-charset:.1251
    )
endif()