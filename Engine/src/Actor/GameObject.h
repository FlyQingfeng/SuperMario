#ifndef ENGINE_GAMEOBJECT_H
#define ENGINE_GAMEOBJECT_H

#include <string>
#include <memory>
#include "../../libs/raylib-cpp/include/raylib-cpp.hpp"
#include "ClassFactory.h"
#include "DefType.h"
#include "Register/ClassTypeRegistry.h"

namespace Engine {
    class SceneBase;
    class Component;

    class GameObject {
    public:

        friend class SceneBase;

        // ============ 类型信息 ============
        // 获取类型名
        virtual std::string_view getTypeName() const {
            return getStaticTypeName();
        }
        virtual unsigned int getTypeId() const {
            return getStaticTypeId();
        }

        void setName(const std::string & name);

        std::string getName() const {
            return name_;
        };

        static constexpr std::string_view getStaticTypeName() {
            return "GameObject";
        }
        static unsigned int getStaticTypeId() {
            return game_object::getGameObjectRegisteredTypeId<GameObject>();
        }

        // ============ 生命周期 ============
        virtual bool init();
        virtual void update(float deltaTime);
        virtual void updateComponents(float deltaTime);
        virtual void render();
        virtual void renderComponents();
        virtual void destroy();

        virtual ~GameObject();

        // 禁止拷贝
        GameObject(const GameObject&) = delete;
        GameObject& operator=(const GameObject&) = delete;

        // ============  getter/setter ============
        bool isActive() const { return active_; }
        void setActive(bool active) { active_ = active; }

//组件相关
    public:
        bool addComponent(Ref<Engine::Component> component);
        bool addComponent(std::string name, Ref<Engine::Component> component);
        void removeComponent(const std::string& name);

        int getComponentNum();


        Ref<Component> getComponent(const std::string& name);

        template<class T, std::enable_if_t<std::is_base_of_v<Engine::Component, T>, int> = 0>
        std::vector<Ref<Engine::Component>> getComponents() {
            return component_type_map_[T::getStaticTypeName()];
        }

        template<typename T, std::enable_if_t<std::is_base_of_v<Engine::Component, T>, int> = 0>
        Ref<T> getComponent(const std::string &name) {
            auto it = components_.find(name);
            if (it == components_.end()) return nullptr;
            auto component = std::dynamic_pointer_cast<T>(it->second);
            if (!component) {
                return nullptr;
            }
            return component;
        }

        template<typename T, std::enable_if_t<std::is_base_of_v<Engine::Component, T>, int> = 0>
        Ref<T> getComponent() {
            auto it = components_.find(T::getComponentStaticTypeName().data());
            if (it == components_.end()) return nullptr;
            auto component = std::dynamic_pointer_cast<T>(it->second);
            if (!component) {
                return nullptr;
            }
            return component;
        }

        //启用tick
        void enableTick(bool enable) {
            tick_enable_ = enable;
        }
        bool isTickEnable() const {
            return tick_enable_;
        }
    protected:
        std::unordered_map<std::string, Ref<Engine::Component>> components_;
        //组件类型对应的全部组件
        std::unordered_map<std::string, std::vector<Ref<Engine::Component>>> component_type_map_;

    protected:
        GameObject();

        std::string name_;

        bool active_;           // 是否激活
        bool markedForDestroy_; // 是否标记销毁

        //启用tick
        bool tick_enable_ = true;
    };

    // ============ 智能指针类型 ============
    using GameObjectPtr = std::shared_ptr<GameObject>;
    using GameObjectWeakPtr = std::weak_ptr<GameObject>;


    // ============ 类声明宏 ============
    #define DECLARE_GAMEOBJECT_CLASS(ClassName) \
    public: \
        static constexpr std::string_view getStaticTypeName() { return #ClassName; } \
        std::string_view getTypeName() const override { return #ClassName; } \
        unsigned int getTypeId() const override { return getStaticTypeId();}\
        static unsigned int getStaticTypeId() { \
            return ::Engine::game_object::getGameObjectRegisteredTypeId<ClassName>(); \
        }

    #define DECLARE_GAMEOBJECT_CLASS_AS(ClassName, TypeName) \
    public: \
        static constexpr std::string_view getStaticTypeName() { return TypeName; } \
        std::string_view getTypeName() const override { return TypeName; } \
        unsigned int getTypeId() const override { return getStaticTypeId();}\
        static unsigned int getStaticTypeId() { \
        return ::Engine::game_object::getGameObjectRegisteredTypeId<ClassName>(); \
        }



} // namespace Engine

#endif // ENGINE_GAMEOBJECT_H