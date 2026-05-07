cmake_minimum_required(VERSION 3.16)
project(DungeonCrawler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============================================================================
# Fetch Raylib automatically — no manual installation needed!
# FetchContent downloads, builds, and links Raylib as part of this project.
# ============================================================================
include(FetchContent)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        5.5       # Latest stable release
    GIT_SHALLOW    TRUE      # Don't download full history
)

# Disable Raylib examples and extras to speed up build
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(raylib)

# ============================================================================
# Project sources
# ============================================================================
set(SOURCES
    main.cpp
    src/Entity.cpp
    src/Player.cpp
    src/Enemy.cpp
    src/Game.cpp
)

set(HEADERS
    include/Types.h
    include/Item.h
    include/Weapon.h
    include/Inventory.h
    include/GameObject.h
    include/Entity.h
    include/Player.h
    include/Enemy.h
    include/Game.h
)

# ============================================================================
# Build executable
# ============================================================================
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Add our include directory so #include "Player.h" works from src/ files
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Link Raylib
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# On Windows, suppress the console window for Release builds (optional)
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE $<CONFIG:Release>
    )
endif()
