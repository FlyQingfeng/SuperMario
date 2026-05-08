//
// Created by Administrator on 2026/5/7.
//

#ifndef SUPERMARIOPROJECT_TRANSFORM2D_H
#define SUPERMARIOPROJECT_TRANSFORM2D_H
#include "raylib-cpp.hpp"
namespace Engine {
    class Transform2D {

    public:
        Transform2D();
        Transform2D(float x, float y, float rot, float sx, float sy);
        Transform2D(RVector2 pos, float rot, RVector2 scale);
        ~Transform2D();
    public:
        void setPosition(const RVector2& pos) {
            position_.x=pos.x;
            position_.y=pos.y;
        }
        void setRotation(float rot){rotation_ = rot;}
        void setScale(const RVector2& scale){scale_=scale;}

        [[nodiscard]] const RVector2& getPosition() const { return position_; }
        [[nodiscard]] float getRotation() const { return rotation_; }
        [[nodiscard]] const RVector2& getScale() const { return scale_; }

        [[nodiscard]] RVector2 getWorldPosition() const { return position_; }

        void translate(float dx, float dy);
        void translate(RVector2  pos);
        void scale(float sx, float sy);
        void scale(RVector2  scale);
    private:
        RVector2 position_;
        float rotation_;
        RVector2 scale_;
    };
}



#endif //SUPERMARIOPROJECT_TRANSFORM2D_H