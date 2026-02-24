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


    void render() override;

    RRectangle getBounds() const override;
};

#endif //SUPERMARIOPROJECT_SCENEOBJECT_H
