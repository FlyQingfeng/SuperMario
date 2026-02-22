//
// Created by Administrator on 2026/2/21.
//

#include "Sprite.h"


bool Engine::Sprite::init() {
    GameObject::init();
    paper2D_=loadPaper2D();
    return true;
}

void Engine::Sprite::update(float deltaTime) {
    GameObject::update(deltaTime);
}

void Engine::Sprite::render() {
    GameObject::render();
    if (paper2D_.id != 0) {
        DrawTextureEx(paper2D_, position_, rotation_, scale_.x, color_);
    }
#ifdef ENGINE_DEBUG
    DrawRectangleLinesEx( getBounds(), 1, YELLOW);
    DrawText(name_.c_str(), position_.x, position_.y, 20, BLUE);
#endif

}

void Engine::Sprite::destroy() {
    GameObject::destroy();
}

Engine::Sprite::~Sprite() {
}

// ============ 变换 ============
void Engine::Sprite::translate(float dx, float dy) {
    position_.x += dx;
    position_.y += dy;
}

void Engine::Sprite::scale(float sx, float sy) {
    scale_.x *= sx;
    scale_.y *= sy;
    size_.x *= sx;
    size_.y *= sy;
}

// ============ 碰撞 ============
Rectangle Engine::Sprite::getBounds() const {
    return {
        position_.x,
        position_.y,
        size_.x * scale_.x,
        size_.y * scale_.y
    };
}

bool Engine::Sprite::checkCollision(const Engine::Sprite* other) const {
    if (!other || !active_ || !other->active_) {
        return false;
    }

    Rectangle myBounds = getBounds();
    Rectangle otherBounds = other->getBounds();

    return CheckCollisionRecs(myBounds, otherBounds);
}


Engine::Sprite::Sprite(Vector2 pos, Vector2 size, Vector2 scale, float rotation, Color color) \
    : position_(pos),
      size_(size),
      scale_(scale),
      rotation_(rotation),
      color_(color)
{
}

Texture Engine::Sprite::loadPaper2D() {
    return paper2D_;
}
