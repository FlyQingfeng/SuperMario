//
// Created by Administrator on 2026/2/21.
//

#ifndef SUPERMARIOPROJECT_SPRITE_H
#define SUPERMARIOPROJECT_SPRITE_H
#include <complex.h>

#include "GameObject.h"
#include "Component/TransformComponent2D.h"

namespace Engine {
    class Sprite : public GameObject{
        DECLARE_GAMEOBJECT_CLASS(Sprite)
        REGISTER_CLASS_5_ARGS(GameObject, Sprite, raylib::Vector2, raylib::Vector2, raylib::Vector2, float, raylib::Color)
    public:

        bool init() override;

        void update(float deltaTime) override;

        void render() override;

        void destroy() override;

        ~Sprite() override;

        // ============  getter/setter ============
        raylib::Vector2 getPosition() const {
            return transform_->getPosition();
        }
        virtual void setPosition(float x, float y) {
            transform_->setPosition(RVector2{x,y});
        }
        virtual void setPosition(RVector2 pos) {
            transform_->setPosition(pos);
        }

        raylib::Vector2 getSize() const { return size_; }
        virtual void setSize(float width, float height) { size_ = RVector2{width, height}; }
        virtual void setSize(raylib::Vector2 size) { size_ = size; }

        virtual float getRotation() const {
            return transform_->getRotation();
        }
        virtual void setRotation(float rotation) {
            transform_->setPosition(rotation);
        }

        raylib::Color getColor() const { return color_; }
        void setColor(raylib::Color color) { color_ = color; }

        // ============ 变换 ============
        virtual void translate(float dx, float dy);
        virtual void scale(float sx, float sy);

        // ============ 碰撞 ============
        virtual raylib::Rectangle getBounds() const;
        virtual bool checkCollision(const Engine::Sprite* other) const;
        virtual void collisionHandle(const Engine::Sprite* other);

        // Sprite();
        Sprite(raylib::Vector2 pos ={0,0}, raylib::Vector2 size={0,0}, raylib::Vector2 scale={1,1}, float rotation=0,raylib::Color color=WHITE);

        virtual Ref<const RTexture>  loadPaper2D();


        void DrawPaper2D(raylib::Rectangle source, raylib::Rectangle dest, raylib::Vector2 origin);

        //翻转
        void setFlip(bool is_flip);
        void flip();
        void setFlipX(bool is_flip);
        void flipX();
        void setFlipY(bool is_flip);
        void flipY();
        bool getIsFlipX() const {
            return is_flip_x_;
        }
        bool getIsFlipY() const {
            return is_flip_y_;
        }

        Ref<Component2D::TransformComponent2D> getTransform() const {
            return transform_;
        }
    private:
        bool is_flip_x_=false;
        bool is_flip_y_=false;
        Ref<Component2D::TransformComponent2D> transform_;

    protected:
        Ref<const RTexture>  paper2D_;//绘制的图片

        raylib::Vector2 size_;          // 大小
        raylib::Color color_;           // 颜色

        friend class SpriteState;
    };
}



#endif //SUPERMARIOPROJECT_SPRITE_H