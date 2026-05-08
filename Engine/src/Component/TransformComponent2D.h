//
// Created by Administrator on 2026/2/24.
//

#ifndef SUPERMARIOPROJECT_TRANSFORMCOMPONENT2D_H
#define SUPERMARIOPROJECT_TRANSFORMCOMPONENT2D_H
#include "Transform2D.h"
#include "Component.h"
#include "raylib-cpp.hpp"
namespace Engine::Component2D {
    class TransformComponent2D : public Component{
        DECLARE_GAMEOBJECT_COMPONENT_CLASS(TransformComponent2D)
    public:

        explicit TransformComponent2D(float x = 0.0f, float y = 0.0f, float rot = 0.0f, float sx = 1.0f, float sy = 1.0f);
        TransformComponent2D(RVector2 pos, float rot, RVector2 scale);
        ~TransformComponent2D() override = default;

        bool init() override;
        void update(float deltaTime) override;
        void render() override;
        void destroy() override;

        void setPosition(const RVector2& pos);
        void setRotation(float rot);
        void setScale(const RVector2& scale);

        [[nodiscard]] const RVector2& getPosition() const { return transform_.getPosition(); }
        [[nodiscard]] float getRotation() const { return transform_.getRotation(); }
        [[nodiscard]] const RVector2& getScale() const { return transform_.getScale(); }
        [[nodiscard]] const Engine::Transform2D& getTransform() const { return transform_; }

        void translate(float dx, float dy);
        void translate(RVector2  pos);
        void scale(float sx, float sy);
        void scale(RVector2  scale);
    private:
        Engine::Transform2D transform_;
    };
} // Engine

#endif //SUPERMARIOPROJECT_TRANSFORM2D_H