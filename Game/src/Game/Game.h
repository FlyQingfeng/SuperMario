//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIO_GAME_H
#define SUPERMARIO_GAME_H


#include <Engine.h>
#include <vector>
#include <memory>

namespace Game {
    class SuperMarioGame: public Engine::GameBase {
    public:
        static SuperMarioGame& instance();
        SuperMarioGame();
        ~SuperMarioGame() override;

        bool initialize() override;

        void update(float deltaTime) override;

        void render() override;

        void renderUi() override;

        void shutdown() override;

        RCamera2D & getCamera2D();
    protected:
        void loadAssets() override;
        Ref<Engine::SceneBase> loadLevel(const std::string &name) override;
        RCamera2D camera2d_;

        //游戏预加载的材质资源
        std::vector<Ref<const RTexture>> textures_;
    };

} // namespace Game

#endif //SUPERMARIO_GAME_H