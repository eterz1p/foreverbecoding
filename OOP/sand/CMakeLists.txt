cmake_minimum_required(VERSION 3.16)
project(Sand)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")

# Add SDL submodule (expects CMakeLists.txt in external/SDL)
add_subdirectory(external/sdl)
add_subdirectory(external/sdl_ttf)

# Create executable
add_executable(${PROJECT_NAME} WIN32 src/main.cpp
                                    
                                     src/utils/random.cpp
                                     src/utils/noise_gen.cpp

                                     src/graphics/graphics_core.cpp
                                     src/graphics/graphics_font.cpp
                                     src/graphics/graphics_tileset.cpp
                                     src/graphics/graphics_rendering.cpp 

                                     src/game/game_core.cpp
                                     src/game/game_data_loader.cpp 
                                     src/game/game_menu.cpp
                                     src/game/world_gen.cpp
                                     src/game/game_objects.cpp )

# Copy res folder to binary folder every time project is built.
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/res $<TARGET_FILE_DIR:${PROJECT_NAME}>/res
    COMMENT "Copying resources to executable directory"
)

# Copy data folder to binary folder every time project is built.
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/data $<TARGET_FILE_DIR:${PROJECT_NAME}>/data
    COMMENT "Copying data to executable directory"
)

target_compile_definitions(${PROJECT_NAME} PRIVATE DEBUG) #define debug

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
    -Wshadow
    -Wconversion
    -Wsign-conversion
)

# Link against SDL3
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3 SDL3_ttf::SDL3_ttf)

# Include project headers
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include)
# 3rd-party headers – suppress warnings
target_include_directories(${PROJECT_NAME} SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/external_headers)
