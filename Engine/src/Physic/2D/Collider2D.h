//
// Created by Administrator on 2026/2/21.
//

#ifndef SUPERMARIOPROJECT_COLLIDER2D_H
#define SUPERMARIOPROJECT_COLLIDER2D_H
#include "raylib.h"
#include "Component/Component.h"

namespace Engine::Physic2D {

    class Collider2D : public Engine::Component{
        DECLARE_GAMEOBJECT_COMPONENT_CLASS(Collider2D)
    public:
        Collider2D();
        Collider2D(Rectangle rec);
        bool isOverlap(const Collider2D* other);//是否重叠
    private:
        Rectangle rec_ = { 0,0,0,0 };
    };

}

#endif //SUPERMARIOPROJECT_COLLIDER2D_H