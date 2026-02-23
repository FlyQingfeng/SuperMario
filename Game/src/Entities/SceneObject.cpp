//
// Created by Administrator on 2026/2/23.
//

#include "SceneObject.h"

RRectangle SceneObject::getBounds() const {
    return {
        position_.x,
        position_.y,
        size_.x * scale_.x,
        size_.y * scale_.y
    };
}
