//
// Created by Administrator on 2026/2/23.
//

#ifndef SUPERMARIOPROJECT_SCENEOBJECT_H
#define SUPERMARIOPROJECT_SCENEOBJECT_H
#include "Actor/Sprite.h"


class SceneObject : public Engine::Sprite{
    DECLARE_GAMEOBJECT_CLASS(SceneObject)
public:
    using Sprite::Sprite;

    bool init() override;

    void render() override;

    RRectangle getBounds() const override;

    void setSize(float width, float height) override;
    void setSize(raylib::Vector2 size) override;

private:
    void updatePhysicsBodyBounds();
};

#endif //SUPERMARIOPROJECT_SCENEOBJECT_H
