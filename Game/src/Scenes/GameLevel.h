#pragma once
#include "Scene/SceneBase.h"
#include "Entities/Player/Player.h"
#include <array>

struct Assets {
    std::shared_ptr<Texture2D> player, tiles, items, enemies, title;
    std::array<std::shared_ptr<Texture2D>, 4> backgrounds{};
    bool load(const std::string &root);
    void unload();
};
class GameLevel : public Feather2D::SceneBase {
  public:
    bool bind(Assets &assets, cJSON *config);
    bool load(cJSON *map, int index);
    void update(double dt) override;
    void render() override;
    void step(int dir, bool jump, bool held, bool run = false, bool down = false);
    static constexpr float tick = 1.f / 120;
    Rectangle bounds() const { return hero.getBounds(); }
    int coins = 0, falls = 0, score = 0;
    float seconds = 0;
    bool complete = false, jumpSoundEnabled = true, debug = false;
    bool onFloor() const { return hero.onFloor(); }
    bool isBig() const { return hero.isBig(); }
    int mushroomCount() const { return int(mushrooms.size()); }
    int section() const { return area; }
    int enemyCount() const { return int(enemies.size()); }
    int blockCount() const { return int(blocks.size()); }

  private:
    enum Kind { Terrain, Brick, Box, MushroomBox, Used, Lift, Broken };
    struct Block {
        Rectangle rect;
        Kind kind;
        float speed = 0, lo = 0, hi = 0;
        bool vertical = false;
    };
    struct Mushroom {
        Rectangle rect;
        float rise = 40, vx = 135, vy = 0;
    };
    struct Enemy {
        Rectangle rect;
        int type;
        float origin;
        bool dead = false;
    };
    struct Area {
        float left, right;
        Vector2 spawn;
    };
    struct Portal {
        float x, targetY;
        int destination;
        bool down;
    };
    std::vector<Block> blocks;
    std::vector<Mushroom> mushrooms;
    float protection = 0;
    bool pendingGrowth = false;
    void updateMushrooms();
    void hurt();
    std::vector<Enemy> enemies;
    std::vector<Vector2> money;
    std::vector<Portal> portals;
    std::vector<Area> areas;
    Assets *art = nullptr;
    Player hero;
    int stage = 0, area = 0, standing = -1;
    float scroll = 0, remaining = 0, finish = 0, coinTime = 0;
    Vector2 popup{};
    bool queued = false;
    void enter(int section);
    void die();
    void collect(Vector2 at);
    void moveLifts();
    void collide(Rectangle previous);
};
