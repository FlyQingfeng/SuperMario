//
// Created by Administrator on 2026/2/23.
//

#ifndef SUPERMARIOPROJECT_SCENEOBJECT_H
#define SUPERMARIOPROJECT_SCENEOBJECT_H
#include "Actor/Sprite.h"


class SceneObject : public Engine::Sprite{
    DECLARE_GAMEOBJECT_CLASS(SceneObject)
    REGISTER_CLASS_2_ARGS(GameObject, SceneObject, Vector2, Vector2);
public:
    using Sprite::Sprite;

    RRectangle getBounds() const override;
};

#endif //SUPERMARIOPROJECT_SCENEOBJECT_H
