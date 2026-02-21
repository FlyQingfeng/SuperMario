//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIOPROJECT_PLAYER_H
#define SUPERMARIOPROJECT_PLAYER_H
#include "Actor/Actor.h"
#include "Actor/Sprite.h"


class Player : public Engine::Sprite{
    DECLARE_GAMEOBJECT_CLASS_AS(Player,"Player")
    REGISTER_CLASS_1_ARG(GameObject, Player,Vector2)
    REGISTER_CLASS_5_ARGS(GameObject, Player,Vector2, Vector2, Vector2, float, Color)
public:
    using Sprite::Sprite;

    bool init() override;

    void update(float deltaTime) override;

    void render() override;

    void destroy() override;

    ~Player() override;


};


#endif //SUPERMARIOPROJECT_PLAYER_H