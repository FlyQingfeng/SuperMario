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
    if (paper2D_&&paper2D_->IsValid()) {
        paper2D_->Draw(position_, rotation_, scale_.x, color_);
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
raylib::Rectangle Engine::Sprite::getBounds() const {
    return {
        position_.x - size_.x/2,
        position_.y - size_.y/2,
        size_.x * scale_.x,
        size_.y * scale_.y
    };
}

bool Engine::Sprite::checkCollision(const Engine::Sprite* other) const {
    if (!other || !active_ || !other->active_) {
        return false;
    }

    raylib::Rectangle myBounds = getBounds();
    raylib::Rectangle otherBounds = other->getBounds();

    return CheckCollisionRecs(myBounds, otherBounds);
}


Engine::Sprite::Sprite(raylib::Vector2 pos, raylib::Vector2 size, raylib::Vector2 scale, float rotation, raylib::Color color) \
    : position_(pos),
      size_(size),
      scale_(scale),
      rotation_(rotation),
      color_(color)
{
}

Ref<const RTexture> Engine::Sprite::loadPaper2D() {
    return paper2D_;
}

void Engine::Sprite::DrawPaper2D(raylib::Rectangle source, raylib::Rectangle dest, raylib::Vector2 origin) {
    if (!paper2D_->IsValid()) {
        return;
    }
    if (is_flip_x_) {
        source.width*=-1;
    }
    if (is_flip_y_) {
        // source.height*=-1;
    }
    paper2D_->Draw(source, dest, origin,rotation_, color_);
}

void Engine::Sprite::setFlip(bool is_flip) {
    is_flip_x_=is_flip;
    is_flip_y_=is_flip;
}

void Engine::Sprite::flip() {
    is_flip_x_=!is_flip_x_;
    is_flip_y_=!is_flip_y_;
}

void Engine::Sprite::setFlipX(bool is_flip) {
    is_flip_x_=is_flip;
}

void Engine::Sprite::flipX() {
    is_flip_x_=!is_flip_x_;
}

void Engine::Sprite::setFlipY(bool is_flip) {
    is_flip_y_=is_flip;
}

void Engine::Sprite::flipY() {
    is_flip_y_=!is_flip_y_;
}
