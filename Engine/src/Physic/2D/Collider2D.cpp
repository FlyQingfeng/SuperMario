//
// Created by Administrator on 2026/2/21.
//

#include "Collider2D.h"
namespace Engine::Physic2D {
    Collider2D::Collider2D() {
    }

    Collider2D::Collider2D(Rectangle rec) {
        rec_ = rec;
    }

    bool Collider2D::isOverlap(const Collider2D *other) {
        if (!(rec_.x+rec_.width < other->rec_.x || rec_.y+rec_.height<other->rec_.y
        || rec_.x>other->rec_.x+ other->rec_.width ||rec_.y>other->rec_.y+ other->rec_.height))
        {
            return true;
        }
        return false;
    }
}