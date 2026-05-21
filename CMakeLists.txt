cmake_minimum_required(VERSION 3.20)
project(Glimmer VERSION 0.1.0 LANGUAGES CXX)

add_executable(glimmer_app
    src/app/main.cpp
    src/core/molecule.cpp
)

# --- Global Settings ---
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Qt Auto-Moc/Uic/Rcc
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Custom CMake modules
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# --- Dependency Resolution ---
include(FetchContent)

# Qt6
find_package(Qt6 6.6 REQUIRED COMPONENTS 
    Core Widgets 
    3DCore 3DRender 3DInput 3DExtras 
    OpenGL OpenGLWidgets)

# OpenCL
find_package(OpenCL REQUIRED)

# Eigen3 (Try system, fallback to FetchContent)
find_package(Eigen3 3.4 QUIET NO_MODULE)
if(NOT Eigen3_FOUND)
    message(STATUS "Eigen3 not found. Fetching from GitLab...")
    FetchContent_Declare(eigen
        GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
        GIT_TAG 3.4.0)
    FetchContent_MakeAvailable(eigen)
    add_library(Eigen3::Eigen ALIAS eigen)
endif()

# AvogadroLibs
find_package(AvogadroLibs REQUIRED COMPONENTS AvogadroIO AvogadroCore)

# nlohmann/json (Try system, fallback to FetchContent)
find_package(nlohmann_json QUIET)
if(NOT nlohmann_json_FOUND)
    message(STATUS "nlohmann_json not found. Fetching from GitHub...")
    FetchContent_Declare(json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.11.3)
    FetchContent_MakeAvailable(json)
endif()

# --- Main Application Target ---
add_executable(glimmer_app
    src/app/main.cpp
    src/core/molecule.cpp
    # Add additional sources as they are implemented
)

target_include_directories(glimmer_app PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(glimmer_app PRIVATE
    Qt6::Core Qt6::Widgets 
    Qt6::3DCore Qt6::3DRender Qt6::3DInput Qt6::3DExtras 
    Qt6::OpenGL Qt6::OpenGLWidgets
    OpenCL::OpenCL
    Eigen3::Eigen
    AvogadroIO AvogadroCore
    nlohmann_json::nlohmann_json
)

# Compiler warnings & optimizations
target_compile_options(glimmer_app PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Wconversion -O3 -march=native>
    $<$<CXX_COMPILER_ID:MSVC>:/W4 /O2 /arch:AVX2>
)

# --- Testing (Catch2 + CTest) ---
option(GLIMMER_BUILD_TESTS "Build unit tests" ON)
if(GLIMMER_BUILD_TESTS)
    enable_testing()
    find_package(Catch2 QUIET)
    if(NOT Catch2_FOUND)
        FetchContent_Declare(catch2
            GIT_REPOSITORY https://github.com/catchorg/Catch2.git
            GIT_TAG v3.4.0)
        FetchContent_MakeAvailable(catch2)
    endif()
    add_subdirectory(tests)
endif()

# --- Installation & Packaging ---
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(TARGETS glimmer_app
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(DIRECTORY resources/ DESTINATION ${CMAKE_INSTALL_DATADIR}/glimmer)

# CPack Configuration
set(CPACK_PACKAGE_NAME "Glimmer")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_CONTACT "glimmer-dev@community.org")

if(WIN32)
    set(CPACK_GENERATOR "NSIS")
    set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON)
elseif(APPLE)
    set(CPACK_GENERATOR "DragNDrop")
    set(CPACK_BUNDLE_NAME "Glimmer")
else()
    set(CPACK_GENERATOR "AppImage;TGZ")
endif()

include(CPack)