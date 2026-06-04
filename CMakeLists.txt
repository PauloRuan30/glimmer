cmake_minimum_required(VERSION 3.28)
project(GlimmerGPU VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Source discovery
file(GLOB_RECURSE SRC_FILES 
    "src/*.cpp"
    "src/*.hpp"
)

include(FetchContent)

# ============================================================================
# 1. Raylib Configuration (Updated to 5.5 to support modern rlImGui features)
# ============================================================================
FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)

# ============================================================================
# 2. Dear ImGui Configuration
# ============================================================================
FetchContent_Declare(
    imgui_docked
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        docking
)
FetchContent_MakeAvailable(imgui_docked)

if(NOT TARGET imgui)
    add_library(imgui STATIC
        ${imgui_docked_SOURCE_DIR}/imgui.cpp
        ${imgui_docked_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_docked_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_docked_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_docked_SOURCE_DIR}/imgui_demo.cpp
    )
    target_include_directories(imgui BEFORE PUBLIC ${imgui_docked_SOURCE_DIR})
endif()

# ============================================================================
# 3. rlImGui Bindings
# ============================================================================
FetchContent_Declare(
    rlImGui
    GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git
    GIT_TAG        main
)
FetchContent_MakeAvailable(rlImGui)

if(NOT TARGET rlImGui)
    add_library(rlImGui STATIC ${rlimgui_SOURCE_DIR}/rlImGui.cpp)
    target_include_directories(rlImGui BEFORE PUBLIC ${rlimgui_SOURCE_DIR})
    target_link_libraries(rlImGui PUBLIC imgui raylib)
else()
    target_include_directories(rlImGui BEFORE PUBLIC ${rlimgui_SOURCE_DIR})
    target_link_libraries(rlImGui PUBLIC imgui raylib)
endif()

# ============================================================================
# 4. Chemfiles Configuration
# ============================================================================
set(CH_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CH_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(CH_ENABLE_PYTHON OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    chemfiles
    GIT_REPOSITORY https://github.com/chemfiles/chemfiles.git
    GIT_TAG        0.10.4
)

# Prevents duplicate 'uninstall' target collisions from breaking generation
macro(add_custom_target _target_name)
    if("${_target_name}" STREQUAL "uninstall")
        _add_custom_target(chemfiles_uninstall ${ARGN})
    else()
        _add_custom_target(${_target_name} ${ARGN})
    endif()
endmacro()

FetchContent_MakeAvailable(chemfiles)

# Restore standard macro behavior safely after configuration
macro(add_custom_target _target_name)
    _add_custom_target(${_target_name} ${ARGN})
endmacro()

# ============================================================================
# Define Core Application Target
# ============================================================================
add_executable(${PROJECT_NAME} ${SRC_FILES})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    raylib
    imgui
    rlImGui
    chemfiles
)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /WX /utf-8)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()