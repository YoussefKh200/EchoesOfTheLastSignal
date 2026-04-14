cmake_minimum_required(VERSION 3.16)
project(EchoesOfTheLastSignal VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Use pkg-config for SDL2 libraries (more reliable)
find_package(PkgConfig REQUIRED)

pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED SDL2_image)
pkg_check_modules(SDL2_TTF REQUIRED SDL2_ttf)
pkg_check_modules(SDL2_MIXER REQUIRED SDL2_mixer)

# Find Lua (try multiple versions)
find_package(Lua 5.3 QUIET)
if(NOT Lua_FOUND)
    find_package(Lua 5.2 QUIET)
endif()
if(NOT Lua_FOUND)
    find_package(Lua REQUIRED)
endif()

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/src
    ${SDL2_INCLUDE_DIRS}
    ${SDL2_IMAGE_INCLUDE_DIRS}
    ${SDL2_TTF_INCLUDE_DIRS}
    ${SDL2_MIXER_INCLUDE_DIRS}
)

# Lua include directory (handle different find_package conventions)
if(LUA_INCLUDE_DIR)
    include_directories(${LUA_INCLUDE_DIR})
elseif(Lua_INCLUDE_DIR)
    include_directories(${Lua_INCLUDE_DIR})
endif()

# Source files
file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE HEADERS "src/*.hpp")

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(${PROJECT_NAME}
    ${SDL2_LIBRARIES}
    ${SDL2_IMAGE_LIBRARIES}
    ${SDL2_TTF_LIBRARIES}
    ${SDL2_MIXER_LIBRARIES}
)

# Lua library (handle different find_package conventions)
if(LUA_LIBRARIES)
    target_link_libraries(${PROJECT_NAME} ${LUA_LIBRARIES})
elseif(Lua_LIBRARIES)
    target_link_libraries(${PROJECT_NAME} ${Lua_LIBRARIES})
endif()

# Copy assets folder
if(EXISTS ${CMAKE_SOURCE_DIR}/assets)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets)
endif()
