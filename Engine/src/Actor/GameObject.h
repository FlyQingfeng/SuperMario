#ifndef ENGINE_GAMEOBJECT_H
#define ENGINE_GAMEOBJECT_H

#include <string>
#include <memory>
#include "raylib.h"
#include "ClassFactory.h"
#include "Actor/Registery/GameObjctTypeRegistry.h"

namespace Engine {
    class SceneBase;

    class GameObject {
    public:

        friend class SceneBase;

        // ============ 类型信息 ============
        // 获取类型名
        virtual std::string_view getTypeName() const {
            return getStaticTypeName();
        }
        static constexpr std::string_view getStaticTypeName() {
            return "GameObject";
        }
        static unsigned int getTypeId() {
            return game_object::getGameObjectRegisteredTypeId<GameObject>();
        }

        // ============ 生命周期 ============
        virtual bool init();
        virtual void update(float deltaTime);
        virtual void render();
        virtual void destroy();

        virtual ~GameObject();

        // 禁止拷贝
        GameObject(const GameObject&) = delete;
        GameObject& operator=(const GameObject&) = delete;

        // ============  getter/setter ============
        const std::string& getName() const { return name_; }
        void setName(const std::string& name) { name_ = name; }

        Vector2 getPosition() const { return position_; }
        void setPosition(float x, float y) { position_ = {x, y}; }
        void setPosition(Vector2 pos) { position_ = pos; }

        Vector2 getSize() const { return size_; }
        void setSize(float width, float height) { size_ = {width, height}; }
        void setSize(Vector2 size) { size_ = size; }

        float getRotation() const { return rotation_; }
        void setRotation(float rotation) { rotation_ = rotation; }

        Color getColor() const { return color_; }
        void setColor(Color color) { color_ = color; }

        bool isActive() const { return active_; }
        void setActive(bool active) { active_ = active; }

        // ============ 变换 ============
        void translate(float dx, float dy);
        void scale(float sx, float sy);

        // ============ 碰撞 ============
        virtual Rectangle getBounds() const;
        virtual bool checkCollision(const GameObject* other) const;

    protected:
        GameObject();
        GameObject(Vector2 pos);

        std::string name_;
        Vector2 position_;      // 位置
        Vector2 size_;          // 大小
        Vector2 scale_;         // 缩放
        float rotation_;        // 旋转角度（弧度）
        Color color_;           // 颜色
        bool active_;           // 是否激活
        bool markedForDestroy_; // 是否标记销毁

        // 变换矩阵
        Matrix transform_;

    };

    // ============ 智能指针类型 ============
    using GameObjectPtr = std::shared_ptr<GameObject>;
    using GameObjectWeakPtr = std::weak_ptr<GameObject>;


    // ============ 类声明宏 ============
    #define DECLARE_GAMEOBJECT_CLASS(ClassName) \
    public: \
        static constexpr std::string_view getStaticTypeName() { return #ClassName; } \
        std::string_view getTypeName() const override { return #ClassName; } \
        unsigned int getTypeId() const { \
            return ::Engine::game_object::getGameObjectRegisteredTypeId<ClassName>(); \
        } \
       private: \
           struct AutoRegistrar_ { \
               AutoRegistrar_() { \
                   ::Engine::ClassFactory<::Engine::GameObject>::Instance().Register( \
                        #ClassName, \
                        []() -> std::shared_ptr<::Engine::GameObject> { \
                            return std::make_shared<ClassName>(); \
                        } \
                    ); \
              } \
           }; \
    inline static AutoRegistrar_ s_auto_registrar_instance_;

    #define DECLARE_GAMEOBJECT_CLASS_AS(ClassName, TypeName) \
    public: \
        static constexpr std::string_view getStaticTypeName() { return TypeName; } \
        std::string_view getTypeName() const override { return TypeName; } \
        unsigned int getTypeId() const { \
        return ::Engine::game_object::getGameObjectRegisteredTypeId<ClassName>(); \
        } \
    private: \
        struct AutoRegistrar_ { \
            AutoRegistrar_() { \
                ::Engine::ClassFactory<::Engine::GameObject>::Instance().Register( \
                TypeName, \
                []() -> std::shared_ptr<::Engine::GameObject> { \
                    return std::make_shared<ClassName>(); \
                } \
            ); \
        } \
    }; \
    inline static AutoRegistrar_ s_auto_registrar_instance_;



} // namespace Engine

#endif // ENGINE_GAMEOBJECT_H