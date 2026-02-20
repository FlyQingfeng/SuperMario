cmake_minimum_required(VERSION 3.16)
project(SuperMarioProject VERSION 1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 输出项目信息
message(STATUS "===========================================")
message(STATUS "  SuperMario Project")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "===========================================")

# ============ 添加子项目 ============
# 先添加引擎库
add_subdirectory(Engine)

# 再添加游戏主项目（依赖引擎）
add_subdirectory(Game)