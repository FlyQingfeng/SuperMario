//
// Created by Administrator on 2026/2/21.
//

#include "Sprite.h"

#include "Component/TransformComponent2D.h"


bool Engine::Sprite::init() {
    GameObject::init();
    if (addComponent(std::make_shared<Engine::Component2D::TransformComponent2D>())) {
        transform_ = getComponent<Engine::Component2D::TransformComponent2D>();
    }
    paper2D_=loadPaper2D();
    return true;
}

void Engine::Sprite::update(float deltaTime) {
    GameObject::update(deltaTime);
}

void Engine::Sprite::render() {
    GameObject::render();
}

void Engine::Sprite::destroy() {
    GameObject::destroy();
}

Engine::Sprite::~Sprite() {
}

// ============ 变换 ============
void Engine::Sprite::translate(float dx, float dy) {
    transform_->translate(dx,dy);
}

void Engine::Sprite::scale(float sx, float sy) {
    transform_->scale(sx,sy);
    size_.x *= sx;
    size_.y *= sy;
}

// ============ 碰撞 ============
raylib::Rectangle Engine::Sprite::getBounds() const {
    return {
        transform_->getPosition().x - size_.x/2,
        transform_->getPosition().y - size_.y/2,
        size_.x * transform_->getScale().x,
        size_.y * transform_->getScale().y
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

void Engine::Sprite::collisionHandle(const Engine::Sprite *other) {

}

Engine::Sprite::Sprite(raylib::Vector2 pos, raylib::Vector2 size, raylib::Vector2 scale, float rotation, raylib::Color color)
    : size_(size),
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
    paper2D_->Draw(source, dest, origin,transform_->getRotation(), color_);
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
