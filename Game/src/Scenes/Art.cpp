#include "Art.h"
#include "GameLevel.h"
#include <cmath>
#include <array>
#include <cstdlib>
#include <algorithm>

namespace Art {
static Font uiFont{};

// 只在启动时生成一次字形图集。优先使用可选的自带字体，再查找系统字体。
bool loadFont(const std::string &root) {
    std::string glyphs = "退出模拟步一上下世中体停入全关分加动区单台右启回地城域堡声失奥始存完左已币平开得快"
                         "戏成或撞效时暂最本格档"
                         "次游玩用界碰秒移空管级继绩续菜试误调败超跃跳车返进选通速道部里重金静音马高";
    for (int c = 32; c < 127; ++c)
        glyphs += char(c);
    int count = 0;
    int *points = LoadCodepoints(glyphs.c_str(), &count);
    const char *windows = std::getenv("WINDIR");
    std::string fonts = std::string(windows ? windows : "C:/Windows") + "/Fonts/";
    for (const auto &path :
         {root + "/fonts/ui.ttf", fonts + "Dengb.ttf", fonts + "simhei.ttf", fonts + "msyhbd.ttc"}) {
        if (!FileExists(path.c_str()))
            continue;
        unsigned int bytes = 0;
        auto data = LoadFileData(path.c_str(), &bytes);
        if (!data)
            continue;
        uiFont = LoadFontFromMemory(".ttf", data, int(bytes), 60, points, count);
        UnloadFileData(data);
        if (uiFont.texture.id && uiFont.texture.id != GetFontDefault().texture.id) {
            SetTextureFilter(uiFont.texture, TEXTURE_FILTER_BILINEAR);
            UnloadCodepoints(points);
            return true;
        }
    }
    UnloadCodepoints(points);
    TraceLog(LOG_ERROR, "缺少中文字体，请将中文字体保存为 assets/fonts/ui.ttf");
    return false;
}
void unloadFont() {
    UnloadFont(uiFont);
    uiFont = {};
}
void label(const char *text, int center, int y, Color color, int size) {
    float x = center - MeasureTextEx(uiFont, text, size, .35f).x / 2;
    if (color.r != ink.r || color.g != ink.g || color.b != ink.b)
        DrawTextEx(uiFont, text, {x + .6f, y + .6f}, size, .35f, ink);
    DrawTextEx(uiFont, text, {x, float(y)}, size, .35f, color);
}
} // namespace Art
