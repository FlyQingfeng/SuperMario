// Engine/src/Core/GameObject.cpp
#include "GameObject.h"
#include "Scene/SceneBase.h"
#include <iostream>

namespace Engine {

GameObject::GameObject()
    :GameObject({0,0})
{

}

GameObject::GameObject(Vector2 pos)
    : name_("")
    , position_(pos)
    , size_{1.0f, 1.0f}
    , scale_{1.0f, 1.0f}
    , rotation_(0.0f)
    , color_(WHITE)
    , active_(true)
    , markedForDestroy_(false)
    , transform_({1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1})  // 单位矩阵
{
#ifdef ENGINE_DEBUG
    ENGINE_LOG_DEBUG("[GameObject] Created: %s", name_.c_str());
#endif
}

GameObject::~GameObject() {
#ifdef ENGINE_DEBUG
    ENGINE_LOG_DEBUG("[GameObject] Destroyed: %s", name_.c_str());
#endif
}

// ============ 初始化 ============
bool GameObject::init() {
#ifdef ENGINE_DEBUG
    ENGINE_LOG_DEBUG("[GameObject] Init: %s", name_.c_str());
#endif
    return true;
}

// ============ 更新 ============
void GameObject::update(float deltaTime) {
    // 基类默认不做什么
    // 子类可以重写
}

// ============ 渲染 ============
void GameObject::render() {
    if (!active_) return;

    // 基类绘制一个矩形表示对象
    DrawRectangleRec(getBounds(), color_);

#ifdef ENGINE_DEBUG
    // Debug 模式绘制边界框
    DrawRectangleLinesEx(getBounds(), 1, GREEN);
#endif
}

// ============ 销毁 ============
void GameObject::destroy() {
    markedForDestroy_ = true;
#ifdef ENGINE_DEBUG
    ENGINE_LOG_DEBUG("[GameObject] Destroy: %s", name_.c_str());
#endif
}

// ============ 变换 ============
void GameObject::translate(float dx, float dy) {
    position_.x += dx;
    position_.y += dy;
}

void GameObject::scale(float sx, float sy) {
    scale_.x *= sx;
    scale_.y *= sy;
    size_.x *= sx;
    size_.y *= sy;
}

// ============ 碰撞 ============
Rectangle GameObject::getBounds() const {
    return {
        position_.x,
        position_.y,
        size_.x * scale_.x,
        size_.y * scale_.y
    };
}

bool GameObject::checkCollision(const GameObject* other) const {
    if (!other || !active_ || !other->active_) {
        return false;
    }

    Rectangle myBounds = getBounds();
    Rectangle otherBounds = other->getBounds();

    return CheckCollisionRecs(myBounds, otherBounds);
}

} // namespace Engine