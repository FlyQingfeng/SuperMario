//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIOPROJECT_PLAYER_H
#define SUPERMARIOPROJECT_PLAYER_H
#include "Actor/Actor.h"


class Player : public Engine::Actor{
    // DECLARE_GAMEOBJECT_CLASS(Player)
    DECLARE_GAMEOBJECT_CLASS_AS(Player,"Player")
public:
    bool init() override;

    void update(float deltaTime) override;

    void render() override;

    void destroy() override;

    ~Player() override;
};


#endif //SUPERMARIOPROJECT_PLAYER_H