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
#include "raylib.h"
#include "Actor/ClassFactory.h"


namespace Engine {
    class GameObject;
    class Actor;

    class SceneBase {
    public:

        template<typename T = GameObject, typename... Args, std::enable_if_t<std::is_base_of_v<GameObject, T>, int> = 0>
        Ref<T> createGameObject(const std::string& name, Args&&... args) {
            static_assert(std::is_base_of_v<GameObject, T>, "T 必须继承自 GameObject ");
            //如果已经有该名字的物体
            if (gamObjects_.find(name) != gamObjects_.end()) {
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
            gamObjects_[name] = obj;
            return obj;
        }
        Ref<GameObject> createGameObjectByType(const std::string& type_name);

        bool destroyGameObject(const std::string& name);
        bool destroyGameObject(Ref<GameObject> obj);

        SceneBase() = default;
        virtual bool init();
        virtual void update(double deltaTime);
        virtual void render();
        virtual void destroy();
        virtual ~SceneBase();


        int getGameObjectNum();
        int getGameObjectNum(const std::string& type_name);
    protected:
        std::unordered_map<std::string,int> gameObjectTypeNumMap_;
        std::unordered_map<std::string,Ref<Engine::GameObject>> gamObjects_;


        Camera2D camera_;
        Ref<Engine::Actor> player_;

    };

}

#endif //SUPERMARIOPROJECT_SCENEBASE_H