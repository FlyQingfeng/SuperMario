#include "Art.h"
#include "Logger.h"
#include "Resource/ResourceManager.h"
#include "Utils/FileUtils.h"
#include <cstdlib>

namespace Art {
static std::shared_ptr<Font> uiFont;

// 只在启动时生成一次字形图集。优先使用可选的自带字体，再查找系统字体。
bool loadFont(const std::string &root) {
    std::string glyphs = "退出模拟步一上下世中体停入全关分加动区单台右启回地城域堡声失奥始存完左已币平开得快"
                         "戏成或撞效时暂最本格档"
                         "次游玩用界碰秒移空管级继绩续菜试误调败超跃跳车返进选通速道部里重金静音马高";
    const char *windows = std::getenv("WINDIR");
    std::string fonts = std::string(windows ? windows : "C:/Windows") + "/Fonts/";
    for (const auto &path :
         {root + "/fonts/ui.ttf", fonts + "Dengb.ttf", fonts + "simhei.ttf", fonts + "msyhbd.ttc"}) {
        if (!Feather2D::FileUtils::Exists(path))
            continue;
        uiFont = Feather2D::ResourceManager::Instance().LoadFontForText(path, 60, glyphs);
        if (uiFont) {
            Feather2D::Renderer::SetTextureFilter(uiFont->texture, TEXTURE_FILTER_BILINEAR);
            return true;
        }
    }
    FEATHER2D_LOG_ERROR("缺少中文字体，请将中文字体保存为 assets/fonts/ui.ttf");
    return false;
}
void unloadFont() {
    uiFont.reset();
}
void label(const std::string &text, int center, int y, Color color, int size) {
    float x = center - Feather2D::Renderer::MeasureTextEx(*uiFont, text, size, .35f).x / 2;
    if (color.r != ink.r || color.g != ink.g || color.b != ink.b)
        Feather2D::Renderer::DrawTextEx(*uiFont, text, {x + .6f, y + .6f}, size, .35f, ink);
    Feather2D::Renderer::DrawTextEx(*uiFont, text, {x, float(y)}, size, .35f, color);
}
} // namespace Art
