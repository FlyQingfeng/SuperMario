//
// Created by Administrator on 2026/5/7.
//

#ifndef SUPERMARIOPROJECT_SCENECOMPONENT2D_H
#define SUPERMARIOPROJECT_SCENECOMPONENT2D_H
#include "Component.h"
#include "Transform2D.h"

namespace Engine::Component2D {
    class TransformComponent2D;
}

namespace Engine::Component2D {
    class SceneComponent2D : public Component{
    public:
        DECLARE_GAMEOBJECT_COMPONENT_CLASS(SceneComponent2D)
        ~SceneComponent2D() override;

        bool init() override;

        void update(float deltaTime) override;

        void render() override;

        void destroy() override;


        //相对缩放
        void setPosition(const RVector2& pos);
        void setRotation(float rot);
        void setScale(const RVector2& scale);

        [[nodiscard]] const RVector2& getPosition() const { return transform_.getPosition(); }
        [[nodiscard]] float getRotation() const { return transform_.getRotation(); }
        [[nodiscard]] const RVector2& getScale() const { return transform_.getScale(); }

        [[nodiscard]] const RVector2& getWorldPosition() const { return world_transform_.getPosition(); }
        [[nodiscard]] float getWorldRotation() const { return world_transform_.getRotation(); }
        [[nodiscard]] const RVector2& getWorldScale() const { return world_transform_.getScale(); }


        Ref<Engine::Component2D::TransformComponent2D> getTransformComponent() const { return transform_component_; }
    protected:
        Ref<Engine::Component2D::TransformComponent2D> transform_component_ = nullptr;
        Engine::Transform2D world_transform_;
        Engine::Transform2D transform_;

    };
}

#endif //SUPERMARIOPROJECT_SCENECOMPONENT_H