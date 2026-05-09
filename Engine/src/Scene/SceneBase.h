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
            if (gameObjectTypeMap_.find(type_str)==gameObjectTypeMap_.end()) {
                gameObjectTypeMap_[type_str]=std::vector<Ref<Engine::GameObject>>();
            }
            gameObjectTypeMap_[type_str].push_back(obj);
            gameObjects_[name] = obj;
            return obj;
        }
        Ref<GameObject> createGameObjectByType(const std::string& type_name);

        bool destroyGameObject(const std::string& name);
        bool destroyGameObject(Ref<GameObject> obj);

        explicit SceneBase(Engine::GameBase *gameBase);

        virtual bool init();
        virtual void update(double deltaTime);
        virtual void render();
        virtual void destroy();
        virtual ~SceneBase();

        virtual bool isInit() const;

        int getGameObjectNum();
        int getGameObjectNum(const std::string& type_name);


        std::vector<Ref<GameObject>> getGameObjects();
        std::vector<Ref<GameObject>> getGameObjects(const std::string& type_name);

        template<class T>
        std::vector<Ref<T>> getGameObjects() {
            std::vector<Ref<T>> result;
            std::string type_name = T::getStaticTypeName().data();
            if (gameObjectTypeMap_.find(type_name) != gameObjectTypeMap_.end()) {
                for (const auto& obj : gameObjectTypeMap_[type_name]) {
                    auto casted_obj = std::dynamic_pointer_cast<T>(obj);
                    if (casted_obj) {
                        result.push_back(casted_obj);
                    }
                }
            }
            return result;
        }

        virtual Engine::GameBase* getGame();
    protected:
        bool isInit_=false;

        std::unordered_map<std::string,std::vector<Ref<Engine::GameObject>>> gameObjectTypeMap_;
        std::unordered_map<std::string,Ref<Engine::GameObject>> gameObjects_;

        Engine::GameBase* gameBase_=nullptr;
    };

}

#endif //SUPERMARIOPROJECT_SCENEBASE_H