//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIO_GAME_H
#define SUPERMARIO_GAME_H


#include "Engine.h"
#include <vector>
#include <memory>

namespace Game {

    class SuperMarioGame {
    public:
        SuperMarioGame();
        ~SuperMarioGame();

        bool initialize();
        void update();
        void render();
        void shutdown();

    private:
        void loadAssets();
        Ref<Engine::SceneBase> loadLevel(const std::string& name);
        void handleInput();

        // 资源
        Texture2D playerTexture;
        Texture2D tilesetTexture;

        Ref<Engine::SceneBase> currenScenes_;

    };

} // namespace Game

#endif //SUPERMARIO_GAME_H