#pragma once

#include "GameBase.h"
#include "raylib-cpp.hpp"

namespace Engine {

class SceneBase;

class GameBase3D : public GameBase {
public:
    static GameBase3D& instance();

    ~GameBase3D() override;

    bool initialize() override;
    void update(float deltaTime) override;
    void render() override;
    void renderUi() override;
    void shutdown() override;

    RCamera3D& getCamera3D();

    Ref<Engine::SceneBase> loadLevel(const std::string& name) override;
protected:
    GameBase3D();
    void loadAssets() override;

    RCamera3D camera3d_;
    std::vector<Ref<const RTexture>> textures_;
};

} // namespace Engine