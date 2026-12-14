# Game/CMakeLists.txt
cmake_minimum_required(VERSION 3.16)
project(SuperMario VERSION 1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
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
# 只需要链接 Feather2D，不需要直接链接 raylib/cjson
target_link_libraries(${PROJECT_NAME} PRIVATE
        Feather2D
)

# ============ 编译定义 ============
target_compile_definitions(${PROJECT_NAME} PRIVATE
        $<$<CONFIG:Debug>:GAME_DEBUG>
        GAME_VERSION="${PROJECT_VERSION}"
        ASSETS_PATH="${CMAKE_CURRENT_SOURCE_DIR}/../assets"
)

if(WIN32)
    target_link_libraries(SuperMario PRIVATE imm32 comctl32)
endif()

if(MINGW)
    # 静态链接 GCC 运行库，使启动程序无需配置 MinGW 的 PATH。
    target_link_options(SuperMario PRIVATE -static)
    add_custom_command(TARGET SuperMario POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "$<TARGET_FILE:raylib>" "$<TARGET_FILE_DIR:SuperMario>"
            VERBATIM)
endif()

message(STATUS "  Game: ${PROJECT_NAME} configured")

if(BUILD_TESTING)
    add_executable(RouteTests tests/RouteTests.cpp
            src/Scenes/GameLevel.cpp src/Scenes/MapRenderer.cpp src/Scenes/Art.cpp src/Entities/Player/Player.cpp)
    target_include_directories(RouteTests PRIVATE src)
    target_link_libraries(RouteTests PRIVATE Feather2D)
    if(MINGW)
        target_link_options(RouteTests PRIVATE -static)
        add_custom_command(TARGET RouteTests POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "$<TARGET_FILE:raylib>" "$<TARGET_FILE_DIR:RouteTests>")
    endif()
    if(MINGW AND CMAKE_OBJDUMP)
        add_test(NAME raylib_imports COMMAND "${CMAKE_COMMAND}"
                "-DOBJDUMP=${CMAKE_OBJDUMP}" "-DGAME=$<TARGET_FILE:SuperMario>"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/CheckRaylibImports.cmake")
    endif()
    add_test(NAME routes COMMAND RouteTests "${CMAKE_CURRENT_SOURCE_DIR}/../assets/data/maps")
endif()

# 只打包本作使用的资源，保留原练习工程的素材目录。
install(TARGETS SuperMario RUNTIME DESTINATION . COMPONENT SuperMario)
if(MINGW)
    install(FILES "$<TARGET_FILE:raylib>" DESTINATION . COMPONENT SuperMario)
endif()
set(ASSET_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../assets")
install(DIRECTORY "${ASSET_DIR}/data/maps" "${ASSET_DIR}/data/player" DESTINATION assets/data COMPONENT SuperMario)
install(DIRECTORY "${ASSET_DIR}/resources/graphics" DESTINATION assets/resources COMPONENT SuperMario)
install(FILES "${ASSET_DIR}/resources/music/main_theme.ogg"
              "${ASSET_DIR}/resources/music/stage_clear.wav"
        DESTINATION assets/resources/music COMPONENT SuperMario)
foreach(sound small_jump coin stomp bump pipe powerup powerup_appears brick_smash)
    install(FILES "${ASSET_DIR}/resources/sound/${sound}.ogg"
            DESTINATION assets/resources/sound COMPONENT SuperMario)
endforeach()
