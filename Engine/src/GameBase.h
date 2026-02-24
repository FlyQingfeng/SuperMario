//
// Created by Administrator on 2026/2/21.
//

#ifndef SUPERMARIOPROJECT_GAME_H
#define SUPERMARIOPROJECT_GAME_H
#include <string>
#include "DefType.h"

namespace Engine {
    class SceneBase;

    class GameBase {
    public:
        static GameBase& instance();
        virtual ~GameBase();

        virtual bool initialize();
        virtual void update(float deltaTime);
        virtual void render();
        virtual void renderUi();
        virtual void shutdown();
    protected:
        GameBase();
        virtual void loadAssets();
        virtual Ref<Engine::SceneBase> loadLevel(const std::string &name);
        Ref<Engine::SceneBase> currenScenes_;
    };

}



#endif //SUPERMARIOPROJECT_GAME_H