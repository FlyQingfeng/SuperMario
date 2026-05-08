//
// Created by Administrator on 2026/2/24.
//

#include "TransformComponent2D.h"

namespace Engine::Component2D {
    TransformComponent2D::TransformComponent2D(float x, float y, float rot, float sx, float sy)
        : transform_(x, y,rot, sx, sy) {
    }

    TransformComponent2D::TransformComponent2D(RVector2 pos, float rot, RVector2 scale)
        : transform_(pos, rot, scale)
    {

    }

    bool TransformComponent2D::init() {
        setActive(true);
        return Component::init();
    }

    void TransformComponent2D::update(float deltaTime) {
    }

    void TransformComponent2D::render() {
    }

    void TransformComponent2D::destroy() {
    }

    void TransformComponent2D::setPosition(const RVector2& pos) {
        transform_.setPosition(pos);
    }

    void TransformComponent2D::setRotation(float rot) {
        transform_.setRotation( rot);
    }

    void TransformComponent2D::setScale(const RVector2& s) {
        transform_.setScale(s);
    }

    void TransformComponent2D::translate(float dx, float dy) {
        transform_.translate(dx,dy);
    }

    void TransformComponent2D::translate(RVector2 pos) {
        transform_.translate(pos);
    }

    void TransformComponent2D::scale(float sx, float sy) {
        transform_.scale(sx,sy);
    }

    void TransformComponent2D::scale(RVector2 scale) {
        transform_.scale(scale);
    }
} // Engine