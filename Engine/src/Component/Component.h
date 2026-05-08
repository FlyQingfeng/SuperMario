//
// Created by Administrator on 2026/2/21.
//

#ifndef SUPERMARIOPROJECT_COMMONENTBASE_H
#define SUPERMARIOPROJECT_COMMONENTBASE_H
#include <string_view>

#include "Actor/GameObject.h"
#include  "Register/ClassTypeRegistry.h"

namespace Engine {
    class Component {
    public:
        virtual std::string_view getComponentTypeName() const {
            return getComponentStaticTypeName();
        }
        virtual unsigned int getComponentTypeId() const {
            return getComponentStaticTypeId();
        }
        static constexpr std::string_view getComponentStaticTypeName() {
            return "Component";
        }
        static unsigned int getComponentStaticTypeId() {
            return game_object_component::getGameObjectComponentRegisteredTypeId<Component>();
        }
    public:
        void setGameObject(Engine::GameObject* game_object) {
            game_object_ = game_object;
        }
        Engine::GameObject* getGameObject() const {
            return game_object_;
        }
        Component()=default;
        virtual ~Component()=default;

        virtual bool init();
        virtual void update(float deltaTime);
        virtual void render();
        virtual void destroy();

        [[nodiscard]] bool isActive() const { return is_active_; }
        void setActive(bool active) { is_active_ = active; }

        [[nodiscard]] bool isInit() const { return is_init_; }

        virtual void onAdd();
        virtual void onRemove();

    private:
        bool is_init_=false;
        Engine::GameObject* game_object_= nullptr;
        bool is_active_=false;
    };


    #define DECLARE_GAMEOBJECT_COMPONENT_CLASS(ClassName) \
    public: \
        static constexpr std::string_view getComponentStaticTypeName() { return #ClassName; } \
        std::string_view getComponentTypeName() const override { return #ClassName; } \
        unsigned int getComponentTypeId() const override { return getComponentStaticTypeId();}\
        static unsigned int getComponentStaticTypeId() { \
            return ::Engine::game_object_component::getGameObjectComponentRegisteredTypeId<ClassName>(); \
        }
}



#endif //SUPERMARIOPROJECT_COMMONENTBASE_H