//
// Created by Administrator on 2026/5/8.
//

#ifndef SUPERMARIOPROJECT_PHYSICMANAGER_H
#define SUPERMARIOPROJECT_PHYSICMANAGER_H
#include <vector>

#include "Component/PhysicsBody2D.h"

namespace Engine::System {
    class PhysicManager2D {
    public:
        static PhysicManager2D& getInstance();
        void update(float deltaTime);
        void render();
        bool addPhysicsBody(Engine::Component2D::PhysicsBody2D* physicsBody);
        void removePhysicsBody(Engine::Component2D::PhysicsBody2D* physicsBody);

        void clear();
    private:
        std::vector<Engine::Component2D::PhysicsBody2D*> physicsBodies;
    };
}



#endif //SUPERMARIOPROJECT_PHYSICMANAGER_H