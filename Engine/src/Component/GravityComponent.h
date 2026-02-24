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

        const RVector2& getGravity() const { return gravityVector; }
        float getGravityScale() const { return gravityScale; }
        bool isEnabled() const { return isEnabled_; }

    private:
        Ref<PhysicsBody2D> targetBody; // Reference to the body it affects
        Vector2 gravityVector;
        float gravityScale;
        bool isEnabled_;
    };

} // Engine

#endif //SUPERMARIOPROJECT_GRAVITYCOMPONENT_H