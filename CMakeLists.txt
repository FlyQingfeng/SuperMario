cmake_minimum_required(VERSION 3.25)
project(SuperMarioProject VERSION 1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 26)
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

# ============ 引擎依赖 ============
# Feather2D 为独立仓库。查找顺序：
#   1. 显式指定 -DFEATHER2D_DIR=...
#   2. 本仓库内子模块/目录 external/Feather2D
#   3. 与 SuperMario 同级的 ../Feather2D
# 也支持 -DFEATHER2D_USE_FETCHCONTENT=ON -DFEATHER2D_REPO_URL=... 自动拉取。
include(CTest)
option(FEATHER2D_USE_FETCHCONTENT "Fetch Feather2D from FEATHER2D_REPO_URL" OFF)
set(FEATHER2D_REPO_URL "" CACHE STRING "Git URL of the Feather2D repository (FetchContent)")
set(FEATHER2D_GIT_TAG "main" CACHE STRING "Git tag/branch of Feather2D (FetchContent)")
set(FEATHER2D_DIR "" CACHE PATH "Path to the Feather2D repository")

if(FEATHER2D_USE_FETCHCONTENT)
    if(NOT FEATHER2D_REPO_URL)
        message(FATAL_ERROR "FEATHER2D_USE_FETCHCONTENT=ON 需要设置 -DFEATHER2D_REPO_URL=...")
    endif()
    include(FetchContent)
    FetchContent_Declare(Feather2D
            GIT_REPOSITORY "${FEATHER2D_REPO_URL}"
            GIT_TAG "${FEATHER2D_GIT_TAG}")
    FetchContent_MakeAvailable(Feather2D)
    message(STATUS "  Feather2D: fetched from ${FEATHER2D_REPO_URL}")
else()
    if(NOT FEATHER2D_DIR)
        if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/Feather2D/CMakeLists.txt")
            set(FEATHER2D_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/Feather2D")
        elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../Feather2D/CMakeLists.txt")
            set(FEATHER2D_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Feather2D")
        endif()
    endif()
    if(NOT EXISTS "${FEATHER2D_DIR}/CMakeLists.txt")
        message(FATAL_ERROR
                "未找到独立引擎仓库 Feather2D。\n"
                "请将 Feather2D 克隆到 ${CMAKE_CURRENT_SOURCE_DIR}/../Feather2D，"
                "或添加 git submodule 到 external/Feather2D，"
                "或使用 -DFEATHER2D_DIR=<路径> 指定。")
    endif()
    message(STATUS "  Feather2D: ${FEATHER2D_DIR}")
    add_subdirectory("${FEATHER2D_DIR}" "${CMAKE_BINARY_DIR}/Feather2D")
endif()

# 游戏主项目（依赖引擎目标 Feather2D）
add_subdirectory(Game)
