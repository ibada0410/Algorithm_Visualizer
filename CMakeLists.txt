cmake_minimum_required(VERSION 3.16)
project(AlgoVisualizer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Output the .exe directly to the project root folder
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

# Auto-download SFML via FetchContent (no manual install needed)
include(FetchContent)
FetchContent_Declare(
    SFML
    URL                 https://github.com/SFML/SFML/archive/refs/tags/2.6.1.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(SFML_BUILD_AUDIO    OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK  OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS   OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(SFML)

set(SOURCES
    src/main.cpp
    src/UIElements.cpp
    src/MenuScene.cpp
    src/AVLScene.cpp
    src/HeapScene.cpp
    src/GraphScene.cpp
    src/MSTScene.cpp
    src/DijkstraScene.cpp
)

add_executable(AlgoVisualizer ${SOURCES})
target_include_directories(AlgoVisualizer PRIVATE src)
target_link_libraries(AlgoVisualizer PRIVATE sfml-graphics sfml-window sfml-system)

# Static linking for Windows + MinGW
if(WIN32)
    target_compile_definitions(AlgoVisualizer PRIVATE SFML_STATIC)
    target_link_options(AlgoVisualizer PRIVATE
        "-Wl,--defsym,_setjmp=__intrinsic_setjmp"
        -static-libgcc
        -static-libstdc++
        "-Wl,-Bstatic,--whole-archive" -lwinpthread "-Wl,-Bdynamic,--no-whole-archive"
    )
    target_link_libraries(AlgoVisualizer PRIVATE opengl32 winmm gdi32 ucrt)
endif()
