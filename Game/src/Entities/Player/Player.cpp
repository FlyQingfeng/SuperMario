#include "Player.h"
#include "Graphics/Renderer.h"
#include <algorithm>
#include <cmath>

bool Player::bind(Texture2D image, cJSON *config) {
    auto sets = cJSON_GetObjectItem(config, "image_frames");
    auto read = [&](const char *key, Frames &frames) {
        auto list = cJSON_GetObjectItem(sets, key);
        if (!image.id || cJSON_GetArraySize(list) < int(frames.size()))
            return false;
        texture_ = image;
        for (int i = 0; i < int(frames.size()); ++i) {
            auto frame = cJSON_GetArrayItem(list, i);
            auto get = [frame](const char *key) {
                return float(cJSON_GetNumberValue(cJSON_GetObjectItem(frame, key)));
            };
            frames[i] = {get("x"), get("y"), get("width"), get("height")};
            auto r = frames[i];
            if (!(r.x >= 0 && r.y >= 0 && r.width > 0 && r.height > 0 && r.x + r.width <= image.width &&
                  r.y + r.height <= image.height))
                return false;
        }
        return true;
    };
    return read("right_small_normal", smallFrames) && read("right_big_normal", bigFrames);
}
void Player::setBig(bool value) {
    if (big == value)
        return;
    float feet = position_.y + size_.y;
    big = value;
    size_.y = big ? 84.f : 42.f;
    position_.y = feet - size_.y;
    transformTime = .36f;
}
void Player::spawn(Vector2 feet) {
    transformTime = 0;
    setSize(32, big ? 84 : 42);
    setPosition(feet.x - 16, feet.y - size_.y);
    vx = vy = grace = buffer = stride = 0;
    grounded = false;
    facing = 1;
}
void Player::land(float y) {
    position_.y = y - size_.y;
    vy = 0;
    grace = .085f;
    grounded = true;
}
void Player::hitCeiling(float bottom) {
    position_.y = bottom;
    vy = 0;
}
void Player::hitWall(float x) {
    position_.x = x;
    vx = 0;
}
void Player::bounce() {
    vy = -525;
    grace = 0;
    grounded = false;
}

bool Player::move(float dt, int direction, bool pressed, bool held, bool run) {
    transformTime = std::max(0.f, transformTime - dt);
    if (direction)
        facing = direction;
    float accel = (grounded ? 2450 : 1460) * dt;
    vx += std::clamp(direction * (run ? 485.f : 345.f) - vx, -accel, accel);
    buffer = pressed ? .115f : buffer - dt;
    bool launch = buffer > 0 && grace > 0;
    if (launch) {
        vy = -890;
        buffer = grace = 0;
    }
    grace -= dt;
    if (!held && vy < -400)
        vy = std::min(-400.f, vy + 2900 * dt);
    vy = std::min(950.f, vy + 1780 * dt);
    position_.x += vx * dt;
    position_.y += vy * dt;
    if (grounded)
        stride += std::abs(vx) * dt;
    grounded = false;
    return launch;
}
void Player::render() {
    int i = !grounded ? 4 : std::abs(vx) < 5 ? 0 : 1 + int(stride / 18) % 3;
    bool showBig = big != (transformTime > 0 && int(transformTime * 18) % 2 != 0);
    auto src = (showBig ? bigFrames : smallFrames)[i];
    float height = showBig ? 84.f : 42.f;
    float w = src.width * 2.68f;
    src.width *= facing;
    Feather2D::Renderer::DrawTexturePro(
        texture_, src,
        {std::round(position_.x + 16 - w / 2), std::round(position_.y + size_.y - height), w, height}, {}, 0,
        WHITE);
}
