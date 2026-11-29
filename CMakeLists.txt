SET(execName ZED_Project)
cmake_minimum_required(VERSION 3.20)
project(ProblemasTipicosCC VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.5
)
FetchContent_MakeAvailable(imgui)

find_package(OpenGL REQUIRED)

file(GLOB_RECURSE CORE_SOURCES
    "src/model/*.cpp"
    "src/verifiers/*.cpp"
    "src/presets/*.cpp"
    "src/parsers/*.cpp"
)

add_library(cc_core STATIC ${CORE_SOURCES})
target_include_directories(cc_core PUBLIC include)
target_compile_options(cc_core PRIVATE -Wall -Wextra -Wpedantic)

file(GLOB_RECURSE UI_SOURCES
    "src/ui/*.cpp"
    "src/main.cpp"
)

add_executable(problemas_tipicos_ui
    ${UI_SOURCES}
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(problemas_tipicos_ui PRIVATE
    include
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(problemas_tipicos_ui PRIVATE
    cc_core
    glfw
    OpenGL::GL
)
