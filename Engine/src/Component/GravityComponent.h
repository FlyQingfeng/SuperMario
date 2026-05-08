//
// Created by Administrator on 2026/2/24.
//

#ifndef SUPERMARIOPROJECT_GRAVITYCOMPONENT_H
#define SUPERMARIOPROJECT_GRAVITYCOMPONENT_H
#include "Component.h"

namespace Engine::Component2D {
    class PhysicsBody2D;

    class GravityComponent : public Component {
    public:
        DECLARE_GAMEOBJECT_COMPONENT_CLASS(GravityComponent)

        GravityComponent();
        ~GravityComponent() override = default;

        bool init() override;
        void update(float deltaTime) override;
        void render() override; // Debug
        void destroy() override;

        void setGravity(const RVector2& gravity);
        void setGravityScale(float scale);
        void setEnabled(bool enabled);

        RVector2 getGravity() const { return gravityVector_; }
        float getGravityScale() const { return gravityScale_; }
        bool isEnabled() const { return isEnabled_; }

    private:
        Ref<PhysicsBody2D> targetBody_; // Reference to the body it affects
        Vector2 gravityVector_;
        float gravityScale_;
        bool isEnabled_;
    };

} // Engine

#endif //SUPERMARIOPROJECT_GRAVITYCOMPONENT_H