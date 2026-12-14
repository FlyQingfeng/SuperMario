#pragma once
#include "Scenes/GameLevel.h"
#include <array>
#include <memory>
#include <filesystem>

namespace Game {
class SuperMarioGame {
  public:
    bool initialize();
    void update();
    void render();
    void shutdown();
    bool quitting() const { return quit; }

  private:
    enum class Screen { Menu, Play, Pause, Clear };
    struct Record {
        int score = 0;
        float best = 0;
    };
    void start();
    void save();
    enum class Action { None, Prev, Next, Confirm, Pause, Restart, Menu, Mute, JumpSound, Debug, Quit };
    Action buttons(bool draw);
    void menu();
    void overlay();
    Screen screen = Screen::Menu;
    std::array<Record, 4> records{};
    struct JsonFree {
        void operator()(cJSON *p) const { cJSON_Delete(p); }
    };
    std::array<std::unique_ptr<cJSON, JsonFree>, 4> maps;
    Assets assets;
    GameLevel level;
    RenderTexture2D canvas{};
    std::filesystem::path savePath;
    int lastCursor = MOUSE_CURSOR_DEFAULT;
    int selected = 0;
    bool quit = false, saveFailed = false, frozen = false;
};
} // namespace Game
