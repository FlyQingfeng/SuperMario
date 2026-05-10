#pragma once

#include "GameBase.h"
#include "raylib-cpp.hpp"

namespace Engine {

class SceneBase;

class GameBase2D : public GameBase {
public:
    static GameBase2D& instance();

    ~GameBase2D() override;

    bool initialize() override;
    void update(float deltaTime) override;
    void render() override;
    void renderUi() override;
    void shutdown() override;

    RCamera2D& getCamera2D();

    Ref<Engine::SceneBase> loadLevel(const std::string& name) override;
protected:
    GameBase2D();
    void loadAssets() override;

    RCamera2D camera2d_;
    std::vector<Ref<const RTexture>> textures_;
};

} // namespace Engine