//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIOPROJECT_MAINUISENCE_H
#define SUPERMARIOPROJECT_MAINUISENCE_H

#include "Engine.h"

class MainUIScene : public Engine::SceneBase{
public:
    using Engine::SceneBase::SceneBase;

    bool init() override;

    void update(double deltaTime) override;

    void render() override;

    void destroy() override;

    ~MainUIScene() override;
};


#endif //SUPERMARIOPROJECT_MAINUISENCE_H