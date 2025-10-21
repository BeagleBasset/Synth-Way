cmake_minimum_required(VERSION 3.16)
project(Synth-Way LANGUAGES CXX)

# --- C++ standard ---
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Raylib keresése ---
find_package(raylib REQUIRED)

# --- Windows specifikus definiálások ---
if(WIN32)
    # Statikus link, desktop platform, elkerüli az extern "C" overload hibákat
    add_compile_definitions(RAYLIB_STATIC PLATFORM_DESKTOP)
endif()

# --- Fõ játék források ---
file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(${PROJECT_NAME} ${GAME_SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE src)
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

if(WIN32)
    target_compile_definitions(${PROJECT_NAME} PRIVATE RAYLIB_STATIC PLATFORM_DESKTOP)
    set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

# --- HighScoreMaker tool ---
add_executable(HighScoreMaker tools/HighScoreMaker.cpp)
target_link_libraries(HighScoreMaker PRIVATE raylib)

# --- Build output direktórium beállítása (Release/Debug mindkét platformon) ---
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
set_target_properties(HighScoreMaker PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

# --- Res mappa másolása a build outputba ---
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/res
        ${CMAKE_BINARY_DIR}/res
)

# --- HighScore generálása automatikusan build után ---
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND $<TARGET_FILE:HighScoreMaker>
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Generating HighScore.bin using HighScoreMaker..."
)