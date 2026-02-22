cmake_minimum_required(VERSION 3.16)
project(GameEngine VERSION 1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============ 路径定义 ============
set(ENGINE_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(LIBS_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../libs)

# ============ 第三方库：raylib ============
set(RAYLIB_PATH "${LIBS_ROOT}/raylib")
add_library(raylib STATIC IMPORTED)
set_target_properties(raylib PROPERTIES
        IMPORTED_LOCATION "${RAYLIB_PATH}/lib/raylib.lib"
)



# ============ 第三方库：cjson ============
set(CJSON_PATH "${LIBS_ROOT}/cjson")
file(GLOB_RECURSE CJSON_SOURCES CONFIGURE_DEPENDS "${CJSON_PATH}/src/*.c")
add_library(cjson STATIC ${CJSON_SOURCES})
target_include_directories(cjson PUBLIC
        ${CJSON_PATH}/include
)



# ============ 收集引擎源文件 ============
file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
        "${ENGINE_ROOT}/src/*.cpp"
        "${ENGINE_ROOT}/src/*.c"
)

# ============ 创建引擎库 ============
add_library(${PROJECT_NAME} STATIC ${ENGINE_SOURCES})



# ============ 设置包含目录 ============
target_include_directories(${PROJECT_NAME} PUBLIC
        # 引擎头文件（对外暴露）
        ${ENGINE_ROOT}/include
        # 引擎内部头文件
        ${ENGINE_ROOT}/src
        # 第三方库头文件
        ${RAYLIB_PATH}/include
        ${CJSON_PATH}/include
)

# ============ 链接第三方库 ============
target_link_libraries(${PROJECT_NAME} PUBLIC
        raylib
        cjson
)

# ============ 平台特定链接 ============
if(WIN32)
    target_link_libraries(${PROJECT_NAME} PUBLIC
            winmm gdi32 opengl32
    )
elseif(APPLE)
    target_link_libraries(${PROJECT_NAME} PUBLIC OpenGL GL)
elseif(UNIX)
    target_link_libraries(${PROJECT_NAME} PUBLIC GL m pthread dl)
endif()

# ============ 编译定义 ============
target_compile_definitions(${PROJECT_NAME} PUBLIC
        $<$<CONFIG:Debug>:ENGINE_DEBUG>
        ENGINE_VERSION="${PROJECT_VERSION}"
        ENGINE_ASSETS_PATH="${CMAKE_CURRENT_SOURCE_DIR}/../assets"
        ENGINE_RESOURCES_PATH="${CMAKE_CURRENT_SOURCE_DIR}/../assets/resources"
)

# ============ 安装规则（可选） ============
install(TARGETS ${PROJECT_NAME}
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
)
install(DIRECTORY ${ENGINE_ROOT}/include/
        DESTINATION include/Engine
)

message(STATUS "  Engine: ${PROJECT_NAME} configured")