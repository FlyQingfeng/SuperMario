#pragma once

#include "SceneBase.h"

namespace Engine {

class GameBase3D;

class SceneBase3D : public SceneBase {
public:
    SceneBase3D(GameBase3D* gameBase);

    bool init() override;
    void update(double deltaTime) override;
    void render() override;
    void destroy() override;

    GameBase3D* getGame3D();
};

} // namespace Engine