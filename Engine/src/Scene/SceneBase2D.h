#pragma once

#include "SceneBase.h"

namespace Engine {

class GameBase2D;

class SceneBase2D : public SceneBase {
public:
    explicit SceneBase2D(GameBase2D* gameBase);

    bool init() override;
    void update(double deltaTime) override;
    void render() override;
    void destroy() override;

    GameBase2D* getGame2D();
};

} // namespace Engine