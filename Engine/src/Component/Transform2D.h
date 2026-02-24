//
// Created by Administrator on 2026/2/24.
//

#ifndef SUPERMARIOPROJECT_TRANSFORM2D_H
#define SUPERMARIOPROJECT_TRANSFORM2D_H
#include "Component.h"
#include "raylib-cpp.hpp"
namespace Engine::Component2D {
    class Transform2D : public Component {
        DECLARE_GAMEOBJECT_COMPONENT_CLASS(Transform2D)
    public:

        Transform2D(float x = 0.0f, float y = 0.0f, float rot = 0.0f, float sx = 1.0f, float sy = 1.0f);
        Transform2D(RVector2 pos, float rot, RVector2 scale);
        ~Transform2D() override = default;

        bool init() override;
        void update(float deltaTime) override;
        void render() override;
        void destroy() override;

        void setPosition(const RVector2& pos);
        void setRotation(float rot);
        void setScale(const RVector2& scale);

        const RVector2& getPosition() const { return position_; }
        float getRotation() const { return rotation_; }
        const RVector2& getScale() const { return scale_; }

        RVector2 getWorldPosition() const { return position_; }

        void translate(float dx, float dy);
        void translate(RVector2  pos);
        void scale(float sx, float sy);
        void scale(RVector2  scale);
    private:
        RVector2 position_;
        float rotation_;
        RVector2 scale_;
    };
} // Engine

#endif //SUPERMARIOPROJECT_TRANSFORM2D_H