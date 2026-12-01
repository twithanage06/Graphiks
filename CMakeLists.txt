cmake_minimum_required(VERSION 3.16)
# CLAUDE GENERATED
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

# ---------- Display layer (framebuffer + drawing, no SDL) ----------
# Add your Display .cpp files to this list as you create them.
add_library(graphiks_display STATIC
    Display/framebuffer.cpp
)
target_include_directories(graphiks_display PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Display
)
target_link_libraries(graphiks_display PUBLIC graphiks_engine)
target_compile_options(graphiks_display PRIVATE -Wall -Wextra)

# ---------- Desktop simulator (SDL3) ----------
find_package(SDL3 REQUIRED CONFIG)

add_executable(graphiks_sim
    Display/sdl/main.cpp
)
target_link_libraries(graphiks_sim PRIVATE
    graphiks_display
    SDL3::SDL3
)
target_compile_options(graphiks_sim PRIVATE -Wall -Wextra)