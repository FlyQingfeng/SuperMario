//
// Created by Administrator on 2026/2/23.
//

#include "SceneObject.h"


void SceneObject::render() {
    Sprite::render();
    DrawRectangleLinesEx(getBounds(), 1, YELLOW);
}

RRectangle SceneObject::getBounds() const {
    auto transform = getTransform();
    return {
        transform->getPosition().x,
         transform->getPosition().y,
        size_.x * transform->getScale().x,
        size_.y * transform->getScale().y
    };
}
