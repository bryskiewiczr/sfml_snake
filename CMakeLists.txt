cmake_minimum_required(VERSION 3.25)

project(SfmlSnake LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(BUILD_SHARED_LIBS OFF)

include(FetchContent)

# =================================================================
# SFML
# =================================================================

FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.1.0
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SFML)

# =================================================================
# Game
# =================================================================

file(GLOB_RECURSE CPP_SOURCE_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(${PROJECT_NAME}
        src/main.cpp
        ${CPP_SOURCE_FILES}
)

target_link_libraries(${PROJECT_NAME} PRIVATE sfml-graphics)
# FreeType uses HarfBuzz symbols; with static MinGW libraries HarfBuzz must
# appear again after FreeType on the final link line.
target_link_libraries(${PROJECT_NAME} PRIVATE Freetype::Freetype HarfBuzz::HarfBuzz)
target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC ASSETS_PATH="${CMAKE_CURRENT_SOURCE_DIR}/assets/")
