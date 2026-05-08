//
// Created by Administrator on 2026/5/7.
//

#include "Transform2D.h"

Engine::Transform2D::Transform2D()
: position_(RVector2{0, 0}), rotation_(0), scale_(RVector2{1, 1})
{
}

Engine::Transform2D::Transform2D(float x, float y, float rot, float sx, float sy)
: position_(RVector2{x, y}), rotation_(rot), scale_(RVector2{sx, sy})
{
}

Engine::Transform2D::Transform2D(RVector2 pos, float rot, RVector2 scale)
    : position_(pos), rotation_(rot), scale_(scale)
{
}

Engine::Transform2D::~Transform2D() {
}

void Engine::Transform2D::translate(float dx, float dy) {
    position_.x += dx;
    position_.y += dy;
}

void Engine::Transform2D::translate(RVector2 pos) {
    position_ += pos;
}

void Engine::Transform2D::scale(float sx, float sy) {
    scale_.x *= sx;
    scale_.y *= sy;
}

void Engine::Transform2D::scale(RVector2 scale) {
    scale_ *= scale;
}
