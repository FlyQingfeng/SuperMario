//
// Created by Administrator on 2026/2/21.
//

#include "Camera.h"

#include "Engine.h"


Engine::Camera2D::Camera2D(Vector2 offset, float rotation, Vector2 target, float zoom) {
    offset_=offset;
    rotation_=rotation;
    target_=target;
    zoom_=zoom;
}

void Engine::Camera2D::setPostion(Vector2 pos) {
    target_=pos;
}

Vector2 Engine::Camera2D::getPosition() {
    return target_;
}

Camera2D Engine::Camera2D::getRayLibCamera2D() {
    ::Camera2D camera_2d_=::Camera2D{offset_.x,offset_.y,target_.x,target_.y,rotation_,zoom_};
    return camera_2d_;
}
