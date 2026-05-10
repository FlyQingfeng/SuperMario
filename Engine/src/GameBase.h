#pragma once

#include <string>
#include <vector>
#include "DefType.h"
#include "System/UI/UIBaseControls.h"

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

        void setCurrentScene(Ref<SceneBase> scene);
        Ref<SceneBase> getCurrentScene() const;

        virtual Ref<SceneBase> loadLevel(const std::string& name);
    protected:
        GameBase();
        virtual void loadAssets();
        Ref<SceneBase> currenScenes_;
    };

} // namespace Engine