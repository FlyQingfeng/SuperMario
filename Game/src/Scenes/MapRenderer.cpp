#include "GameLevel.h"
#include "Core/Window.h"
#include "Graphics/Renderer.h"
#include "Resource/ResourceManager.h"
#include "Art.h"
#include <format>
#include <cmath>
#include <algorithm>

namespace {
void sprite(const Texture2D &tex, Rectangle src, Rectangle dest) {
    dest.x = std::round(dest.x);
    dest.y = std::round(dest.y);
    Feather2D::Renderer::DrawTexturePro(tex, src, dest, {}, 0, WHITE);
}
} // namespace
bool Assets::load(const std::string &root) {
    auto &resources = Feather2D::ResourceManager::Instance();
    auto read = [&](std::shared_ptr<Texture2D> &tex, const std::string &file) {
        tex = resources.LoadTexture(root + "/resources/graphics/" + file + ".png");
        return tex != nullptr && tex->id != 0;
    };
    for (int i = 0; i < 4; i++)
        if (!read(backgrounds[i], "level_" + std::to_string(i + 1)))
            return false;
    return read(player, "mario_bros") && read(tiles, "tile_set") && read(enemies, "enemies") &&
           read(items, "item_objects") && read(title, "title_screen");
}
void Assets::unload() {
    for (auto &texture : backgrounds)
        texture.reset();
    player.reset();
    tiles.reset();
    enemies.reset();
    items.reset();
    title.reset();
    Feather2D::ResourceManager::Instance().Prune();
}
void GameLevel::render() {
    using namespace Art;
    const Texture2D &bg = *art->backgrounds[stage];
    auto &a = areas[area];
    camera_ = {{std::max(0.f, (1200 - (a.right - a.left)) / 2), 0}, {std::round(scroll), 0}, 0, 1};
    Feather2D::Renderer::BeginMode2D(camera_);
    float scale = 600.f / bg.height;
    sprite(bg, {a.left / scale, 0, (a.right - a.left) / scale, float(bg.height)},
           {a.left, 0, a.right - a.left, 600});
    int frame = int(seconds * 7) % 4;
    auto coin = [&](Vector2 pos) {
        sprite(*art->items, {float(frame * 16), 96, 16, 16}, {pos.x, pos.y, 37, 40});
    };
    for (auto &m : mushrooms) {
        sprite(*art->items, {0, 0, 16, 16}, m.rect);
        if (debug)
            Feather2D::Renderer::DrawRectangleLinesEx(m.rect, 2, MAGENTA);
    }
    for (auto &b : blocks) {
        if (b.kind == Broken)
            continue;
        auto r = b.rect;
        if (r.x + r.width < scroll || r.x > scroll + 1200 || r.x >= a.right)
            continue;
        if (b.kind == Brick)
            sprite(*art->tiles, {16, stage == 1 ? 32.f : 0.f, 16, 16}, r);
        if (b.kind == Used)
            sprite(*art->tiles, {48, 0, 16, 16}, r);
        if (b.kind == Box || b.kind == MushroomBox)
            sprite(*art->items, {float((frame % 3) * 16), 80, 16, 16}, r);
        if (b.kind == Lift)
            for (int j = 0; j < r.width; j += 43)
                sprite(*art->items, {64, 64, 16, 8}, {r.x + j, r.y, 43, 20});
        if (debug)
            Feather2D::Renderer::DrawRectangleLinesEx(r, 2, LIME);
    }
    for (auto c : money)
        if (c.x >= a.left && c.x < a.right)
            coin(c);
    if (coinTime > 0)
        coin({popup.x, popup.y - 44 - 60 * std::sin(coinTime * 9)});
    for (auto &e : enemies) {
        if (e.dead || e.origin < a.left || e.origin >= a.right || e.rect.x < scroll - 150 ||
            e.rect.x > scroll + 1250)
            continue;
        auto r = e.rect;
        int anim = int(seconds * 5) % 2;
        if (e.type == 4) {
            for (int i = 0; i < 6; i++) {
                float angle = seconds * 2 + e.origin;
                Feather2D::Renderer::DrawCircle(int(e.origin + 7 + 17 * i * std::cos(angle)),
                           int(r.y + 43 + 17 * i * std::sin(angle)), 8, ORANGE);
            }
        } else {
            Rectangle src{float(anim * 16), stage == 1 ? 48.f : 16.f, 16, 16};
            if (e.type == 1 || e.type == 2)
                src = {float(96 + anim * 16), 8, 16, 24};
            if (e.type == 3)
                src = {float(192 + anim * 16), 8, 16, 24};
            if (e.type == 5)
                src = {float(592 + anim * 32), 0, 32, 32};
            sprite(*art->enemies, src, r);
        }
        if (debug)
            Feather2D::Renderer::DrawRectangleLinesEx(r, 2, RED);
    }
    if (finish >= a.left && finish <= a.right) {
        if (stage != 3) {
            Feather2D::Renderer::DrawRectangle(int(finish), 80, 5, 416, GREEN);
            Feather2D::Renderer::DrawCircle(int(finish) + 2, 80, 10, LIME);
            sprite(*art->items, {128, 32, 16, 16}, {finish - 42, 96, 43, 43});
        } else
            sprite(*art->items, {96, 0, 16, 16}, {finish, 324, 42, 42});
    }
    if (debug) {
        for (auto &portal : portals) {
            if (portal.down)
                Feather2D::Renderer::DrawRectangleLinesEx({portal.x - 36, portal.targetY - 20, 72, 20}, 3, SKYBLUE);
            else
                Feather2D::Renderer::DrawRectangleLinesEx({portal.x - 14, portal.targetY, 28, 85}, 3, SKYBLUE);
        }
    }
    if (protection <= .55f || int(protection * 14) % 2 == 0)
        hero.render();
    if (debug)
        Feather2D::Renderer::DrawRectangleLinesEx(bounds(), 2, YELLOW);
    Feather2D::Renderer::EndMode2D();
    Feather2D::Renderer::BeginMode2D({{}, {}, 0, 3});
    Feather2D::Renderer::DrawRectangle(0, 0, 400, 19, Feather2D::Renderer::Fade(ink, .73f));
    label(std::format("得分 {:06d}", score), 50, 4);
    label(std::format("金币 {:02d}", coins), 123, 4, gold);
    label(std::format("世界 1 - {}", stage + 1), 202, 4);
    label(std::format("失误 {}", falls), 271, 4);
    label(std::format("{:02d}:{:02d}", int(seconds) / 60, int(seconds) % 60), 332, 4);
    if (debug) {
        Feather2D::Renderer::DrawRectangle(0, 20, 400, 16, Feather2D::Renderer::Fade(ink, .85f));
        label(std::format("X {:.0f}   Y {:.0f}    区域 {}   碰撞体 {}   FPS {}", bounds().x, bounds().y, area,
                         blockCount(), Feather2D::getFPS()),
              200, 23, mint);
    }
    Feather2D::Renderer::EndMode2D();
}
