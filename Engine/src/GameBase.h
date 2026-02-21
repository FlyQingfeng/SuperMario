//
// Created by Administrator on 2026/2/21.
//

#ifndef SUPERMARIOPROJECT_GAME_H
#define SUPERMARIOPROJECT_GAME_H
#include <string>
#include "DefType.h"
#include "Graphics/Camera.h"

namespace Engine {
    class SceneBase;

    class GameBase {
    public:
        GameBase();
        virtual ~GameBase();

        virtual bool initialize();
        virtual void update(float deltaTime);
        virtual void render();
        virtual void renderUi();
        virtual void shutdown();
    protected:
        virtual void loadAssets();
        virtual Ref<Engine::SceneBase> loadLevel(const std::string &name) = 0;
        Ref<Engine::SceneBase> currenScenes_;
    };

}



#endif //SUPERMARIOPROJECT_GAME_H