//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIOPROJECT_MAINUISENCE_H
#define SUPERMARIOPROJECT_MAINUISENCE_H

#include "Feather2D.h"

class MainUIScene : public Feather2D::SceneBase{
public:
    bool init() override;

    void update(double deltaTime) override;

    void render() override;

    void destroy() override;

    ~MainUIScene() override;
};


#endif //SUPERMARIOPROJECT_MAINUISENCE_H