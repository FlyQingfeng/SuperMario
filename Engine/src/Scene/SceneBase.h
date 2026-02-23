//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIOPROJECT_SCENEBASE_H
#define SUPERMARIOPROJECT_SCENEBASE_H
#include <cassert>
#include <map>
#include <string>
#include <vector>

#include "DefType.h"
#include "raylib-cpp.hpp"
#include "Actor/ClassFactory.h"
// #include "Graphics/Camera.h"


namespace Engine {
    class GameBase;
}

namespace Engine {
    class GameObject;
    class Actor;

    class SceneBase {
    public:

        template<typename T = GameObject, typename... Args, std::enable_if_t<std::is_base_of_v<GameObject, T>, int> = 0>
        Ref<T> createGameObject(const std::string& name, Args&&... args) {
            static_assert(std::is_base_of_v<GameObject, T>, "T 必须继承自 GameObject ");
            //如果已经有该名字的物体
            if (gameObjects_.find(name) != gameObjects_.end()) {
                return nullptr;
            }
            auto objptr = new T(std::forward<Args>(args)...);
            auto obj = Ref<T>(objptr);
            obj->setName(name);
            obj->init();
            std::string type_str=T::getStaticTypeName().data();
            if (gameObjectTypeNumMap_.find(type_str)==gameObjectTypeNumMap_.end()) {
                gameObjectTypeNumMap_[type_str]=0;
            }
            gameObjectTypeNumMap_[type_str]++;
            gameObjects_[name] = obj;
            return obj;
        }
        Ref<GameObject> createGameObjectByType(const std::string& type_name);

        bool destroyGameObject(const std::string& name);
        bool destroyGameObject(Ref<GameObject> obj);

        SceneBase(Engine::GameBase *gameBase);

        virtual bool init();
        virtual void update(double deltaTime);
        virtual void render();
        virtual void destroy();
        virtual ~SceneBase();


        int getGameObjectNum();
        int getGameObjectNum(const std::string& type_name);

        virtual Engine::GameBase* getGame();
    protected:
        std::unordered_map<std::string,int> gameObjectTypeNumMap_;
        std::unordered_map<std::string,Ref<Engine::GameObject>> gameObjects_;

        Engine::GameBase* gameBase_=nullptr;
    };

}

#endif //SUPERMARIOPROJECT_SCENEBASE_H