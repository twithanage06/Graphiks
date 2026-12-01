cmake_minimum_required(VERSION 3.16)
#CLAUDE GENERATED
project(Graphiks LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------- Calculator engine (no GUI dependencies) ----------
add_library(graphiks_engine STATIC
    Engine/src/tokeniser.cpp
    Engine/src/parser.cpp
    Engine/src/evaluator.cpp
)
target_include_directories(graphiks_engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Engine/include
)
target_compile_options(graphiks_engine PRIVATE -Wall -Wextra)

# ---------- UI layer (framebuffer + drawing, no SDL, no Qt) ----------
# Add your UI .cpp files to this list as you create them.
add_library(graphiks_ui STATIC
    UI/framebuffer.cpp
)
target_include_directories(graphiks_ui PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/UI
)
target_link_libraries(graphiks_ui PUBLIC graphiks_engine)
target_compile_options(graphiks_ui PRIVATE -Wall -Wextra)

# ---------- Desktop simulator (SDL3) ----------
find_package(SDL3 REQUIRED CONFIG)

add_executable(graphiks_sim
    Platform/sdl/main.cpp
)
target_link_libraries(graphiks_sim PRIVATE
    graphiks_ui
    SDL3::SDL3
)
target_compile_options(graphiks_sim PRIVATE -Wall -Wextra)

# ---------- Old Qt GUI (optional, delete once the simulator replaces it) ----------
find_package(Qt6 QUIET COMPONENTS Widgets)
if(Qt6_FOUND)
    qt_standard_project_setup()
    qt_add_executable(graphiks Display/main.cpp)
    target_link_libraries(graphiks PRIVATE graphiks_engine Qt6::Widgets)
endif()