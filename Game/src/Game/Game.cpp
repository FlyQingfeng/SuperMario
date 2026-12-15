#include "Game.h"
#include "FrameTiming.h"
#include "Feather2D.h"
#include "Scenes/Art.h"
#include <format>
#include <fstream>
#include <algorithm>
#include <cstdlib>
#include <cmath>

namespace Game {
using namespace Art;
namespace fs = std::filesystem;
static auto &audio = Feather2D::AudioManager::Instance();
static auto &input = Feather2D::InputManager::Instance();

bool SuperMarioGame::initialize() {
    std::string root = Feather2D::FileUtils::ApplicationDirectory() + "assets";
    if (!Feather2D::FileUtils::Exists(root + "/data/maps/level_1.json"))
        root = ASSETS_PATH;
    for (int i = 0; i < 4; i++) {
        maps[i].reset(
            Feather2D::FileUtils::LoadJSON(root + "/data/maps/level_" + std::to_string(i + 1) + ".json"));
        if (!level.load(maps[i].get(), i))
            return false;
    }
    std::unique_ptr<cJSON, JsonFree> config(Feather2D::FileUtils::LoadJSON(root + "/data/player/mario.json"));
    if (!assets.load(root) || !level.bind(assets, config.get())) {
        assets.unload();
        return false;
    }
#ifdef _WIN32
    auto home = _wgetenv(L"LOCALAPPDATA");
#else
    auto home = std::getenv("HOME");
#endif
    savePath = (home ? fs::path(home) : fs::path(".")) / "SuperMario" / "progress.txt";
    std::ifstream file(savePath);
    for (auto &r : records) {
        if (!(file >> r.score >> r.best) || r.score < 0 || !std::isfinite(r.best) || r.best < 0)
            break;
    }
    canvas = Feather2D::Renderer::LoadRenderTexture(1200, 600);
    if (!canvas.id) {
        assets.unload();
        return false;
    }
    if (!loadFont(root)) {
        assets.unload();
        Feather2D::Renderer::UnloadRenderTexture(canvas);
        return false;
    }
    audio.Initialize();
    std::string base = root + "/resources/";
    audio.LoadMusic(base + "music/main_theme.ogg");
    audio.LoadSound("jump", base + "sound/small_jump.ogg");
    audio.LoadSound("appear", base + "sound/powerup_appears.ogg");
    audio.LoadSound("grow", base + "sound/powerup.ogg");
    audio.LoadSound("break", base + "sound/brick_smash.ogg");
    audio.LoadSound("coin", base + "sound/coin.ogg");
    audio.LoadSound("stomp", base + "sound/stomp.ogg");
    audio.LoadSound("fall", base + "sound/bump.ogg");
    audio.LoadSound("pipe", base + "sound/pipe.ogg");
    audio.LoadSound("clear", base + "music/stage_clear.wav");
    return true;
}
void SuperMarioGame::save() {
    TIME_PHASE(save);
    auto &r = records[selected];
    r.score = std::max(r.score, level.score);
    if (!r.best || r.best > level.seconds)
        r.best = level.seconds;

    std::error_code ec;
    fs::create_directories(savePath.parent_path(), ec);
    std::ofstream file(savePath);
    for (auto entry : records)
        file << entry.score << " " << entry.best << "\n";
    file.close();
    saveFailed = !file;
}
void SuperMarioGame::start() {
    level.load(maps[selected].get(), selected);
    audio.StopSound("clear");
    audio.StopMusic();
    audio.PlayMusic();
    frozen = false;
    screen = Screen::Play;
}
// 命中检测与绘制使用同一套 400 × 200 布局，避免按钮热区偏移。
SuperMarioGame::Action SuperMarioGame::buttons(bool draw) {
    Vector2 mouse = input.GetMousePosition();
    mouse.x *= 400.f / Feather2D::getScreenWidth();
    mouse.y *= 200.f / Feather2D::getScreenHeight();
    Action hovered = Action::None;
    auto button = [&](Rectangle rect, Action action, const char *text, bool primary = false) {
        bool hot = Feather2D::PointInRect(mouse, rect);
        if (hot)
            hovered = action;
        if (!draw)
            return;
        Color face = hot ? Feather2D::Renderer::ColorFromRGBA(0xffe894ff) : primary ? gold : Feather2D::Renderer::ColorFromRGBA(0x36416aff);
        bool pressed = hot && input.IsMouseButtonDown(MOUSE_BUTTON_LEFT);
        Feather2D::Renderer::DrawRectangleRec({rect.x, rect.y + 1, rect.width, rect.height}, ink);
        if (pressed)
            rect.y += 1;
        Feather2D::Renderer::DrawRectangleRec(rect, face);
        Feather2D::Renderer::DrawRectangleLinesEx(rect, .6f, hot ? WHITE : Feather2D::Renderer::Fade(WHITE, .32f));
        int cx = int(rect.x + rect.width / 2), cy = int(rect.y + (rect.height - 10) / 2);
        label(text, cx, cy, hot || primary ? ink : WHITE);
    };
    switch (screen) {
    case Screen::Menu:
        button({99, 101, 29, 18}, Action::Prev, "<");
        button({272, 101, 29, 18}, Action::Next, ">");
        button({99, 124, 202, 21}, Action::Confirm, "开始游戏   Enter", true);
        button({99, 150, 97, 17}, Action::Debug, level.debug ? "F3 调试已开" : "F3 碰撞调试");
        button({204, 150, 97, 17}, Action::Mute, audio.IsMuted() ? "M 已静音" : "M 声音开启");
        button({350, 6, 44, 17}, Action::Quit, "退出");
        break;
    case Screen::Play:
        button({361, 1, 37, 16}, Action::Pause, "暂停");
        break;
    case Screen::Pause:
        button({91, 78, 218, 20}, Action::Confirm, "继续游戏   Esc", true);
        button({91, 105, 106, 18}, Action::Restart, "R 重玩本关");
        button({203, 105, 106, 18}, Action::Menu, "Q 返回菜单");
        button({91, 130, 106, 18}, Action::Mute, audio.IsMuted() ? "M 已静音" : "M 声音开启");
        button({203, 130, 106, 18}, Action::JumpSound,
               level.jumpSoundEnabled ? "F2 跳跃音效开" : "F2 跳跃音效关");
        break;
    case Screen::Clear:
        button({91, 105, 218, 20}, Action::Confirm, selected == 3 ? "返回菜单   Enter" : "进入下一关   Enter",
               true);
        button({91, 132, 106, 18}, Action::Restart, "R 重玩本关");
        button({203, 132, 106, 18}, Action::Menu, "Q 返回菜单");
        break;
    }
    return hovered;
}
void SuperMarioGame::update() {
    Action hovered = buttons(false);
    int cursor = hovered == Action::None ? MOUSE_CURSOR_DEFAULT : MOUSE_CURSOR_POINTING_HAND;
    if (cursor != lastCursor) {
        Feather2D::Window::setCursor(cursor);
        lastCursor = cursor;
    }
    auto click = input.IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ? hovered : Action::None;
    bool restart = input.IsKeyPressed(KEY_R) || click == Action::Restart;
    bool menuRequested = input.IsKeyPressed(KEY_Q) || click == Action::Menu;
    if (input.IsKeyPressed(KEY_F3) || click == Action::Debug)
        level.debug = !level.debug;
    // 在关卡内冻结模拟，保留相机、碰撞体和性能信息供调试。
    if (screen == Screen::Play && input.IsKeyPressed(KEY_F5)) {
        frozen = !frozen;
        level.debug = true;
    }
    bool confirm = click == Action::Confirm;
    bool back;
    {
        TIME_PHASE(input);
        if (input.IsKeyPressed(KEY_M) || click == Action::Mute)
            audio.ToggleMute();
        if (input.IsKeyPressed(KEY_F2) || click == Action::JumpSound)
            level.jumpSoundEnabled = !level.jumpSoundEnabled;
        if (screen != Screen::Play) {
            confirm |= input.IsKeyPressed(KEY_ENTER) || input.IsKeyPressed(KEY_SPACE);
        }
        back = input.IsKeyPressed(KEY_ESCAPE);
    }
    switch (screen) {
    case Screen::Menu:
        if (back || click == Action::Quit)
            quit = true;
        if (click == Action::Next || input.IsKeyPressed(KEY_RIGHT) || input.IsKeyPressed(KEY_D))
            selected = (selected + 1) % 4;
        if (click == Action::Prev || input.IsKeyPressed(KEY_LEFT) || input.IsKeyPressed(KEY_A))
            selected = (selected + 3) % 4;
        if (confirm)
            start();
        break;
    case Screen::Play:
        if (click == Action::Pause || back || input.IsKeyPressed(KEY_P) || !Feather2D::Window::isFocused()) {
            screen = Screen::Pause;
            audio.SetMusicVolume(.1f);
            break;
        }
        if (restart) {
            start();
            break;
        }
        if (!frozen)
            level.update(Feather2D::getDeltaTime());
        else if (input.IsKeyPressed(KEY_F6))
            level.update(GameLevel::tick);
        if (level.complete) {
            screen = Screen::Clear;
            audio.StopMusic();
            audio.PlaySound("clear");
            save();
        }
        break;
    case Screen::Pause:
        if (back || input.IsKeyPressed(KEY_P) || confirm) {
            screen = Screen::Play;
            audio.SetMusicVolume(.45f);
        } else if (restart) {
            audio.SetMusicVolume(.45f);
            start();
        } else if (menuRequested) {
            audio.SetMusicVolume(.45f);
            audio.StopMusic();
            screen = Screen::Menu;
        }
        break;
    case Screen::Clear:
        if (back || menuRequested) {
            screen = Screen::Menu;
            audio.StopSound("clear");
        } else if (restart)
            start();
        else if (confirm) {
            if (selected < 3) {
                selected++;
                start();
            } else {
                screen = Screen::Menu;
                audio.StopSound("clear");
            }
        }
        break;
    }
}
void SuperMarioGame::menu() {
    const Texture2D &bg = *assets.backgrounds[0];
    Feather2D::Renderer::DrawTexturePro(bg, {0, 0, 448, 224}, {0, 0, 400, 200}, {}, 0, WHITE);
    Feather2D::Renderer::DrawTexturePro(*assets.title, {1, 60, 176, 88}, {119, 5, 162, 81}, {}, 0, WHITE);
    Feather2D::Renderer::DrawTexturePro(*assets.player, {178, 32, 12, 16}, {41, 163, 12, 16}, {}, 0, WHITE);
    Feather2D::Renderer::DrawRectangle(92, 90, 216, 83, Feather2D::Renderer::Fade(ink, .95f));
    const char *names[] = {"地上世界", "地下通道", "空中平台", "城堡"};
    label(std::format("世界 1 - {}    {}", selected + 1, names[selected]), 200, 96, gold);
    auto record = records[selected];
    if (record.best > 0)
        label(std::format("{} 分   {:.2f} 秒", record.score, record.best), 200, 109);
    else
        label("左右选关", 200, 109);
    Feather2D::Renderer::DrawRectangle(0, 179, 400, 21, Feather2D::Renderer::Fade(ink, .82f));
    label("A / D 移动    空格跳跃    Shift 加速    S 下管道    Esc 暂停", 200, 184);
}
void SuperMarioGame::overlay() {
    Feather2D::Renderer::DrawRectangle(0, 0, 400, 200, Feather2D::Renderer::Fade(ink, .52f));
    Feather2D::Renderer::DrawRectangle(74, 44, 252, 112, ink);
    Feather2D::Renderer::DrawRectangle(74, 44, 252, 2, mint);
    if (screen == Screen::Pause) {
        label("游戏暂停", 200, 51, mint, 20);
    } else {
        label(selected == 3 ? "城堡通关" : "本关完成", 200, 48, gold, 18);
        label(std::format("得分 {}    用时 {:.2f} 秒    失误 {} 次", level.score, level.seconds, level.falls),
              200, 72);
        label(saveFailed ? "存档失败" : std::format("最快成绩   {:.2f} 秒", records[selected].best), 200, 87,
              gold);
    }
}
void SuperMarioGame::render() {
    Feather2D::Renderer::BeginTextureMode(canvas);
    Feather2D::Renderer::ClearBackground(ink);
    if (screen != Screen::Menu)
        level.render();
    Feather2D::Renderer::BeginMode2D({{}, {}, 0, 3});
    if (frozen && screen == Screen::Play) {
        Feather2D::Renderer::DrawRectangle(95, 38, 210, 16, Feather2D::Renderer::Fade(ink, .9f));
        label("F5 继续模拟    F6 单步", 200, 41, gold);
    }
    if (screen == Screen::Menu)
        menu();
    else if (screen != Screen::Play)
        overlay();
    buttons(true);
    Feather2D::Renderer::EndMode2D();
    Feather2D::Renderer::EndTextureMode();
    Feather2D::Renderer::DrawTexturePro(canvas.texture, {0, 0, 1200, -600}, {0, 0, 1200, 600},
                                     {0, 0}, 0, WHITE);
}
void SuperMarioGame::shutdown() {
    unloadFont();
    assets.unload();
    audio.Shutdown();
    Feather2D::Renderer::UnloadRenderTexture(canvas);
}
} // namespace Game
