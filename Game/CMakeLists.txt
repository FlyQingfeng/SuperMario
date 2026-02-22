# Game/CMakeLists.txt
cmake_minimum_required(VERSION 3.16)
project(SuperMario VERSION 1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============ 收集游戏源文件 ============
file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
)

# ============ 创建可执行文件 ============
add_executable(${PROJECT_NAME} ${GAME_SOURCES})

# ============ 设置包含目录 ============
target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# ============ 链接游戏引擎 ============
# 只需要链接 Engine，不需要直接链接 raylib/cjson
target_link_libraries(${PROJECT_NAME} PRIVATE
        GameEngine
)

# ============ 编译定义 ============
target_compile_definitions(${PROJECT_NAME} PRIVATE
        $<$<CONFIG:Debug>:GAME_DEBUG>
        GAME_VERSION="${PROJECT_VERSION}"
        GAME_ASSETS_PATH="${CMAKE_CURRENT_SOURCE_DIR}/../assets"
        GAME_RESOURCES_PATH="${CMAKE_CURRENT_SOURCE_DIR}/../assets/resources"
)

# ============ MSVC 特定设置 ============
if(MSVC)
    add_compile_options(/utf-8)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDebugDLL" CACHE STRING "" FORCE)
endif()

message(STATUS "  Game: ${PROJECT_NAME} configured")