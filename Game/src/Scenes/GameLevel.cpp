#include "GameLevel.h"
#include "Physics/PhysicsWorld2D.h"
#include "Game/FrameTiming.h"
#include "Audio/AudioManager.h"
#include "Input/InputManager.h"
#include <algorithm>
#include <cmath>

namespace {
float number(cJSON *row, const char *key, float fallback = 0) {
    auto n = cJSON_GetObjectItem(row, key);
    return cJSON_IsNumber(n) ? float(n->valuedouble) : fallback;
}
auto &sound = Feather2D::AudioManager::Instance();
auto &input = Feather2D::InputManager::Instance();
} // namespace

bool GameLevel::bind(Assets &assets, cJSON *config) {
    art = &assets;
    return hero.bind(*assets.player, config);
}

bool GameLevel::load(cJSON *map, int index) {
    if (index < 0 || index > 3 || !cJSON_IsArray(cJSON_GetObjectItem(map, "ground")))
        return false;
    hero.setBig(false);
    stage = index;
    blocks.clear();
    money.clear();
    areas.clear();
    enemies.clear();
    portals.clear();
    coins = score = falls = 0;
    remaining = seconds = coinTime = finish = 0;
    complete = queued = false;
    cJSON *row;
    cJSON_ArrayForEach(row, cJSON_GetObjectItem(map, "maps")) {
        float x = number(row, "start_x"), right = number(row, "end_x");
        if (right - x < 32)
            return false;
        areas.push_back({x, right, {x + number(row, "player_x"), number(row, "player_y")}});
    }
    // 第三关没有 maps，使用地面数据确定地图末端和出生点。
    float end = 0;
    for (auto name : {"ground", "step", "pipe"}) {
        cJSON_ArrayForEach(row, cJSON_GetObjectItem(map, name)) {
            Rectangle r{number(row, "x"), number(row, "y"), number(row, "width"), number(row, "height")};
            if (r.width <= 0 || r.height <= 0)
                return false;
            end = std::max(end, r.x + r.width);
            blocks.push_back({r, Terrain});
        }
    }
    if (!end)
        return false;
    if (areas.empty())
        areas.push_back({0, end, {110, blocks.front().rect.y}});
    for (auto name : {"box", "brick"}) {
        cJSON_ArrayForEach(row, cJSON_GetObjectItem(map, name)) {
            float x = number(row, "x"), y = number(row, "y");
            // 第一关地上段每块砖独立列出，地下段和第二关用连续砖组。
            int count = (stage == 0 && x < areas[0].right) ? 1 : int(number(row, "brick_num", 1));
            if (count < 1 || count > 256)
                return false;
            Kind kind = Brick;
            if (std::string_view(name) == "box")
                kind = number(row, "type") == 3 ? MushroomBox : Box;
            bool vertical = number(row, "direction") == 1;
            for (int i = 0; i < count; i++) {
                Rectangle r{x + (vertical ? 0 : i * 43), y + (vertical ? i * 43 : 0), 43, 43};
                if (std::none_of(blocks.begin(), blocks.end(),
                                 [&](const Block &b) { return b.rect.x == r.x && b.rect.y == r.y; }))
                    blocks.push_back({r, kind});
            }
        }
    }
    cJSON_ArrayForEach(row, cJSON_GetObjectItem(map, "slider")) {
        blocks.push_back({{number(row, "x"), number(row, "y"), 43 * number(row, "num", 3), 20},
                          Lift,
                          90 * number(row, "velocity", 1),
                          number(row, "range_start"),
                          number(row, "range_end"),
                          number(row, "direction") == 1});
    }
    cJSON_ArrayForEach(row, cJSON_GetObjectItem(map, "coin")) {
        Vector2 pos{number(row, "x"), number(row, "y")};
        if (std::none_of(money.begin(), money.end(), [&](Vector2 a) { return a.x == pos.x && a.y == pos.y; }))
            money.push_back(pos);
    }
    auto addEnemy = [this](cJSON *e) {
        float x = number(e, "x"), y = number(e, "y");
        int kind = int(number(e, "type"));
        float w = kind == 5 ? 70 : 36;
        enemies.push_back({{x, y - w, w, w}, kind, x});
    };
    cJSON_ArrayForEach(row, cJSON_GetObjectItem(map, "enemy")) {
        if (cJSON_GetObjectItem(row, "x"))
            addEnemy(row);
        else
            for (auto group = row->child; group; group = group->next) {
                cJSON *enemy;
                cJSON_ArrayForEach(enemy, group) addEnemy(enemy);
            }
    }
    int exitArea = -1;
    cJSON_ArrayForEach(row, cJSON_GetObjectItem(map, "checkpoint")) {
        int kind = int(number(row, "type"));
        if (kind == 1 || kind == 7)
            finish = number(row, "x");
        if (kind == 5)
            exitArea = int(number(row, "map_index"));
    }
    cJSON_ArrayForEach(row, cJSON_GetObjectItem(map, "checkpoint")) {
        int kind = int(number(row, "type"));
        if (kind != 4 && kind != 6)
            continue;
        int dest = kind == 6 ? int(number(row, "map_index")) : exitArea;
        if (dest < 0 || dest >= int(areas.size()))
            continue;
        float x = number(row, "x"), y = number(row, "y");
        if (kind == 6) {
            x += number(row, "width") / 2;
            for (auto &b : blocks)
                if (b.rect.x <= x && x < b.rect.x + b.rect.width && b.rect.y <= y + 20 &&
                    b.rect.y >= y - 145 && b.rect.height >= 80)
                    y = b.rect.y;
        }
        portals.push_back({x, y, dest, kind == 6});
    }
    enter(0);
    return finish > 0;
}
void GameLevel::enter(int section) {
    mushrooms.clear();
    protection = 0;
    pendingGrowth = false;
    area = section;
    standing = -1;
    hero.spawn(areas[area].spawn);
    scroll = areas[area].left;
    coinTime = 0;
}
void GameLevel::die() {
    hero.setBig(false);
    ++falls;
    sound.PlaySound("fall");
    enter(area);
}
void GameLevel::collect(Vector2 at) {
    ++coins;
    score += 200;
    popup = at;
    coinTime = .35f;
    sound.PlaySound("coin");
}
void GameLevel::update(double dt) {
    remaining += std::min(.1, dt);
    bool held, run, down;
    int dir;
    {
        TIME_PHASE(input);
        queued |= input.IsKeyPressed(KEY_SPACE) || input.IsKeyPressed(KEY_W) ||
                  input.IsKeyPressed(KEY_UP);
        held = input.IsKeyDown(KEY_SPACE) || input.IsKeyDown(KEY_W) || input.IsKeyDown(KEY_UP);
        run = input.IsKeyDown(KEY_LEFT_SHIFT) || input.IsKeyDown(KEY_RIGHT_SHIFT);
        down = input.IsKeyDown(KEY_S) || input.IsKeyDown(KEY_DOWN);
        dir = int(input.IsKeyDown(KEY_D) || input.IsKeyDown(KEY_RIGHT)) -
              int(input.IsKeyDown(KEY_A) || input.IsKeyDown(KEY_LEFT));
    }
    TIME_PHASE(physics);
    while (remaining >= tick && !complete) {
        step(dir, queued, held, run, down);
        queued = false;
        remaining -= tick;
    }
}
void GameLevel::moveLifts() {
    for (int i = 0; i < int(blocks.size()); ++i) {
        auto &b = blocks[i];
        if (b.kind != Lift)
            continue;
        auto &axis = b.vertical ? b.rect.y : b.rect.x;
        float old = axis;
        axis += b.speed * tick;
        if (axis < b.lo || axis > b.hi) {
            b.speed = -b.speed;
            axis = std::clamp(axis, b.lo, b.hi);
        }
        if (standing == i) {
            if (b.vertical)
                hero.land(axis);
            else
                hero.setPosition(hero.getPosition().x + axis - old, hero.getPosition().y);
        }
    }
}
void GameLevel::collide(Rectangle old) {
    auto p = hero.getBounds();
    for (auto &b : blocks) {
        auto r = b.rect;
        if (b.kind == Broken || b.kind == Lift || old.y + old.height <= r.y + .1f ||
            old.y >= r.y + r.height - .1f)
            continue;
        if (old.x + old.width <= r.x && p.x + p.width > r.x)
            hero.hitWall(r.x - p.width);
        if (old.x >= r.x + r.width && p.x < r.x + r.width)
            hero.hitWall(r.x + r.width);
        p = hero.getBounds();
    }
    auto &a = areas[area];
    if (p.x < a.left || p.x + p.width > a.right)
        hero.hitWall(std::clamp(p.x, a.left, a.right - p.width));
    p = hero.getBounds();
    standing = -1;
    int hit = -1;
    for (int i = 0; i < int(blocks.size()); i++) {
        auto &b = blocks[i];
        auto r = b.rect;
        if (b.kind == Broken || p.x + p.width <= r.x || p.x >= r.x + r.width)
            continue;
        if (hero.velocityY() >= 0 && old.y + old.height <= r.y + (b.kind == Lift ? 1.f : .1f) &&
            p.y + p.height >= r.y) {
            hero.land(r.y);
            standing = i;
            p = hero.getBounds();
        } else if (b.kind != Lift && hero.velocityY() < 0 && old.y >= r.y + r.height &&
                   p.y <= r.y + r.height) {
            if (hit < 0 || std::abs(p.x + 16 - r.x - r.width / 2) <
                               std::abs(p.x + 16 - blocks[hit].rect.x - blocks[hit].rect.width / 2))
                hit = i;
        }
    }
    if (hit >= 0) {
        auto &block = blocks[hit];
        auto r = block.rect;
        hero.hitCeiling(r.y + r.height);
        if (block.kind == MushroomBox) {
            block.kind = Used;
            mushrooms.push_back({{r.x + 1.5f, r.y, 40, 40}});
            sound.PlaySound("appear");
        } else if (block.kind == Box) {
            block.kind = Used;
            collect({r.x, r.y});
        } else if (block.kind == Brick && hero.isBig()) {
            block.kind = Broken;
            score += 50;
            sound.PlaySound("break");
        } else
            sound.PlaySound("fall");
    }
}
void GameLevel::hurt() {
    if (protection > 0)
        return;
    if (!hero.isBig()) {
        die();
        return;
    }
    hero.setBig(false);
    protection = 1.7f;
    sound.PlaySound("pipe");
}
void GameLevel::updateMushrooms() {
    auto &zone = areas[area];
    for (auto &m : mushrooms) {
        auto &r = m.rect;
        if (m.rise > 0) {
            float dy = std::min(m.rise, 85 * tick);
            r.y -= dy;
            m.rise -= dy;
            continue;
        }
        auto old = r;
        r.x += m.vx * tick;
        for (auto &b : blocks) {
            if (b.kind == Broken || b.kind == Lift || !Feather2D::PhysicsWorld2D::overlaps(r, b.rect))
                continue;
            if (old.x + old.width <= b.rect.x || old.x >= b.rect.x + b.rect.width) {
                r.x = m.vx > 0 ? b.rect.x - r.width : b.rect.x + b.rect.width;
                m.vx = -m.vx;
                break;
            }
        }
        m.vy = std::min(850.f, m.vy + 1500 * tick);
        r.y += m.vy * tick;
        for (auto &b : blocks) {
            auto floor = b.rect;
            if (b.kind != Broken && r.x + r.width > floor.x && r.x < floor.x + floor.width &&
                old.y + old.height <= floor.y + .01f && r.y + r.height >= floor.y) {
                r.y = floor.y - r.height;
                m.vy = 0;
            }
        }
        if (Feather2D::PhysicsWorld2D::overlaps(r, bounds())) {
            score += 1000;
            pendingGrowth = !hero.isBig();
            sound.PlaySound("grow");
            r.y = 610;
        }
    }
    mushrooms.erase(std::remove_if(mushrooms.begin(), mushrooms.end(),
                                   [&](const Mushroom &m) {
                                       return m.rect.y > 600 || m.rect.x > zone.right ||
                                              m.rect.x + m.rect.width < zone.left;
                                   }),
                    mushrooms.end());
    if (!pendingGrowth)
        return;
    // 低矮通道内先保留奖励，头顶空间足够时再增高碰撞体。
    auto head = bounds();
    head.y -= 42;
    for (auto &b : blocks)
        if (b.kind != Broken && Feather2D::PhysicsWorld2D::overlaps(head, b.rect))
            return;
    hero.setBig(true);
    protection = .55f;
    pendingGrowth = false;
}
void GameLevel::step(int dir, bool jump, bool held, bool run, bool down) {
    if (complete)
        return;
    seconds += tick;
    coinTime -= tick;
    protection -= tick;
    moveLifts();
    auto old = bounds();
    if (hero.move(tick, dir, jump, held, run) && jumpSoundEnabled && !sound.IsMuted())
        sound.PlaySound("jump");
    collide(old);
    updateMushrooms();
    auto p = bounds();
    float center = p.x + 16;
    if (p.y > 600) {
        die();
        return;
    }
    for (auto gate : portals) {
        if (gate.down ? (down && hero.onFloor() && std::abs(center - gate.x) < 36 &&
                         std::abs(p.y + p.height - gate.targetY) < 24)
                      : (dir > 0 && std::abs(p.x + 32 - gate.x) < 14 && p.y + p.height >= gate.targetY + 38 &&
                         p.y + p.height < gate.targetY + 127)) {
            sound.PlaySound("pipe");
            enter(gate.destination);
            return;
        }
    }
    for (auto &c : money)
        if (c.x >= 0 && Feather2D::PhysicsWorld2D::overlaps(p, {c.x, c.y, 32, 40})) {
            collect(c);
            c.x = -1;
        }
    for (auto &e : enemies) {
        if (e.dead || e.origin < areas[area].left || e.origin >= areas[area].right ||
            std::abs(center - e.origin) > 850)
            continue;
        if (e.type == 4) {
            if (protection > 0)
                continue;
            for (int i = 0; i < 6; i++) {
                float angle = seconds * 2 + e.origin;
                if (Feather2D::PhysicsWorld2D::overlaps(p, {e.origin + 17 * i * std::cos(angle),
                                           e.rect.y + 36 + 17 * i * std::sin(angle), 14, 14})) {
                    hurt();
                    return;
                }
            }
            continue;
        }
        if (e.type != 3)
            e.rect.x = e.origin + 65 * std::sin(seconds * 1.7f + e.origin);
        if (!Feather2D::PhysicsWorld2D::overlaps(p, e.rect))
            continue;
        if (e.type < 3 && hero.velocityY() > 0 && old.y + old.height <= e.rect.y + 5) {
            e.dead = true;
            hero.bounce();
            standing = -1;
            score += 100;
            sound.PlaySound("stomp");
        } else if (protection <= 0) {
            hurt();
            return;
        }
    }
    auto &a = areas[area];
    scroll = std::clamp(center - 425, a.left, std::max(a.left, a.right - 1200));
    if (center >= finish && finish >= a.left && finish <= a.right)
        complete = true;
}
