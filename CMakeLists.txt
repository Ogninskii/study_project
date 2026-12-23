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

# === ИСХОДНИКИ В ПОДПАПКАХ ===
add_executable(study
    src/main.cpp

    src/core/NPC.cpp
    src/core/CharacterFactory.cpp

    src/characters/Warrior.cpp
    src/characters/Evil.cpp
    src/characters/Wizard.cpp
    src/characters/Paladin.cpp
    src/characters/Player.cpp

    src/events/GameEvents.cpp
    src/events/GameLog.cpp
    src/events/GameStatistics.cpp
)
# === INCLUDE-ДИРЕКТОРИИ ===
# Чтобы #include "NPC.h" находил файл в src/core, "Warrior.h" — в src/characters и т.д.
target_include_directories(study PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
    ${CMAKE_CURRENT_SOURCE_DIR}/src/characters
    ${CMAKE_CURRENT_SOURCE_DIR}/src/events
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