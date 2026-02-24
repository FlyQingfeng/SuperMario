//
// Created by Administrator on 2026/2/24.
//

#include "Transform2D.h"

namespace Engine::Component2D {
    Transform2D::Transform2D(float x, float y, float rot, float sx, float sy)
        : position_(RVector2{x, y}), rotation_(rot), scale_(RVector2{sx, sy}) {
    }

    Transform2D::Transform2D(RVector2 pos, float rot, RVector2 scale)
        : position_(pos), rotation_(rot), scale_(scale){

    }

    bool Transform2D::init() {
        setActive(true);
        return Component::init();
    }

    void Transform2D::update(float deltaTime) {
    }

    void Transform2D::render() {
    }

    void Transform2D::destroy() {
    }

    void Transform2D::setPosition(const RVector2& pos) {
        position_ = pos;
    }

    void Transform2D::setRotation(float rot) {
        rotation_ = rot;
    }

    void Transform2D::setScale(const RVector2& s) {
        scale_ = s;
    }

    void Transform2D::translate(float dx, float dy) {
        position_.x+=dx;
        position_.y+=dy;
    }

    void Transform2D::translate(RVector2 pos) {
        position_+= pos;
    }

    void Transform2D::scale(float sx, float sy) {
        scale_.x *= sx;
        scale_.y *= sy;
    }

    void Transform2D::scale(RVector2 scale) {
        scale_*= scale;
    }
} // Engine