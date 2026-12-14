cmake_minimum_required(VERSION 3.16)
project(SuperMarioProject VERSION 1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
elseif(MINGW AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

# 输出项目信息
message(STATUS "===========================================")
message(STATUS "  SuperMario Project")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "===========================================")

# ============ 添加子项目 ============
include(CTest)
add_subdirectory(Engine)

# 再添加游戏主项目（依赖引擎）
add_subdirectory(Game)
