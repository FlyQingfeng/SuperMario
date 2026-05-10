#pragma once

#include <Engine.h>

namespace Game {
    class SuperMarioGame : public Engine::GameBase2D {
    public:
        static SuperMarioGame& instance();
        SuperMarioGame();
        ~SuperMarioGame() override;

        bool initialize() override;
        void update(float deltaTime) override;
        void render() override;
        void shutdown() override;

        Ref<Engine::SceneBase> loadLevel(const std::string& name) override;
    protected:
        void loadAssets() override;
    };
} // namespace Game