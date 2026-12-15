#include "Scenes/GameLevel.h"
#include "Utils/FileUtils.h"
#include "Logger.h"
#include <cmath>
#include <cstdio>
#include <memory>
#include <algorithm>

#define CHECK(expr)                                                                                          \
    do {                                                                                                     \
        if (!(expr)) {                                                                                       \
            std::fprintf(stderr, "Check failed at %d: %s\n", __LINE__, #expr);                               \
            return 1;                                                                                        \
        }                                                                                                    \
    } while (false)

int main(int argc, char **argv) {
    CHECK(argc >= 2);
    Feather2D::setTraceLogLevel(LOG_ERROR);
    GameLevel level;
    constexpr int floors[] = {538, 540, 538, 280};
    for (int index = 0; index < 4; index++) {
        std::string path = std::string(argv[1]) + "/level_" + std::to_string(index + 1) + ".json";
        std::unique_ptr<cJSON, decltype(&cJSON_Delete)> doc(Feather2D::FileUtils::LoadJSON(path), cJSON_Delete);
        CHECK(level.load(doc.get(), index));
        doc.reset();
        CHECK(level.enemyCount() > 0 && level.blockCount() > 10);
        for (int n = 0; n < 150; n++)
            level.step(0, false, false);
        CHECK(level.bounds().y + 42 == floors[index] && level.falls == 0);
        float y = level.bounds().y;
        level.step(0, true, true);
        CHECK(level.bounds().y < y);
        for (int n = 0; n < 140; n++)
            level.step(0, false, true);
        CHECK(level.bounds().y == y);
        std::printf("Passed 1-%d: %d blocks, %d enemies\n", index + 1, level.blockCount(),
                    level.enemyCount());
    }
    std::unique_ptr<cJSON, decltype(&cJSON_Delete)> first(
        Feather2D::FileUtils::LoadJSON(std::string(argv[1]) + "/level_1.json"), cJSON_Delete);
    CHECK(level.load(first.get(), 0));
    while (level.bounds().x < 662 && level.seconds < 3)
        level.step(1, false, false);
    for (int n = 0; n < 50; n++)
        level.step(0, false, false);
    for (int i = 0; i < 2; i++) {
        for (int n = 0; n < 140; n++)
            level.step(0, n == 0, true);
        CHECK(level.coins == 1 && level.score == 200);
    }
    CHECK(level.load(first.get(), 0));
    for (int i = 0; i < 540 && !level.falls; ++i)
        level.step(1, false, false);
    CHECK(level.falls == 1 && level.bounds().x == 94);
    CHECK(level.load(first.get(), 0));
    // 仅重设测试出生点，验证第一关的入管、地下金币和返回地面。
    auto spawn = cJSON_GetArrayItem(cJSON_GetObjectItem(first.get(), "maps"), 0);
    // 五连砖的第二块是道具砖。原地等待蘑菇撞上管道折返。
    cJSON_SetNumberValue(cJSON_GetObjectItem(spawn, "player_x"), 922);
    CHECK(level.load(first.get(), 0));
    level.step(0, false, false);
    for (int n = 0; n < 90; n++)
        level.step(0, n == 0, n < 80);
    CHECK(level.mushroomCount() == 1 && !level.isBig() && level.coins == 0);
    for (int n = 0; n < 480; n++)
        level.step(0, false, false);
    CHECK(level.mushroomCount() == 0 && level.isBig() && level.score == 1000);
    CHECK(level.bounds().height == 84 && level.bounds().y + 84 == 538);
    for (int n = 0; n < 130; n++)
        level.step(0, n == 0, true);
    CHECK(level.mushroomCount() == 0 && level.score == 1000);
    // 向左移动一格，验证大形态撞碎普通砖后碰撞体也被移除。
    for (int n = 0; n < 40; ++n)
        level.step(n < 15 ? -1 : 0, false, false);
    for (int n = 0; n < 100; ++n)
        level.step(0, n == 0, true);
    CHECK(level.score == 1050);
    float peak = level.bounds().y;
    for (int n = 0; n < 135; ++n) {
        level.step(0, n == 0, true);
        peak = std::min(peak,level.bounds().y);
    }
    CHECK(peak < 365 && level.score == 1050);
    for (int n = 0; n < 170 && level.isBig(); n++)
        level.step(1, false, false);
    CHECK(!level.isBig() && level.bounds().height == 42 && level.falls == 0);
    for (int n = 0; n < 24; n++)
        level.step(1, false, false);
    CHECK(level.falls == 0);
    cJSON_SetNumberValue(cJSON_GetObjectItem(spawn, "player_x"), 2480);
    cJSON_SetNumberValue(cJSON_GetObjectItem(spawn, "player_y"), 366);
    CHECK(level.load(first.get(), 0));
    level.step(0, false, false, false, true);
    CHECK(level.section() == 1);
    for (int n = 0; n < 100; n++)
        level.step(0, false, false);
    for (int n = 0; n < 400 && level.section() == 1; n++)
        level.step(1, n == 5, n >= 5);
    printf("pipe exit: area %d x%f y%f coins %d\n", level.section(), level.bounds().x, level.bounds().y,
           level.coins);
    CHECK(level.section() == 2 && level.coins > 0);

    // 每个数为起跳的物理帧编号。四关均从原始出生点向右加速，不修改游戏状态。
    const std::vector<int> jumps[] = {{10, 181, 287, 435, 649, 780, 904, 1029, 1127, 1219, 1350, 1553, 1760,
                                       1904, 2070, 2183, 2315, 2413, 2563},
                                      {142,  281,  369,  531,  620,  760,  768,  784,  791,  1013,
                                       1073, 1137, 1241, 1354, 1482, 1628, 1815, 1884, 2035, 2169},
                                      {30, 151, 240, 337, 469, 736, 825, 1051, 1174, 1308, 1422, 1590},
                                      {18, 114, 239, 363, 491, 539, 646, 718, 777, 821, 886, 925, 1055, 1221,
                                       1346, 1479, 1625, 1743, 1832}};
    for (int idx = 0; idx < 4; idx++) {
        first.reset(Feather2D::FileUtils::LoadJSON(std::string(argv[1]) + "/level_" + std::to_string(idx + 1) +
                                                ".json"));
        CHECK(level.load(first.get(), idx));
        auto &route = jumps[idx];
        for (int i = 0; i < 3500 && !level.complete && !level.falls; i++) {
            bool launch = std::binary_search(route.begin(), route.end(), i);
            level.step(1, launch, true, true, true);
        }
        std::printf("1-%d end x %.1f time %.2f falls %d\n", idx + 1, level.bounds().x, level.seconds,
                    level.falls);
        CHECK(level.complete && level.falls == 0);
    }
    return 0;
}
