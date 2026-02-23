//
// Created by Administrator on 2026/2/21.
//

#ifndef SUPERMARIOPROJECT_SPRITE_H
#define SUPERMARIOPROJECT_SPRITE_H
#include "GameObject.h"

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
        raylib::Vector2 getPosition() const { return position_; }
        void setPosition(float x, float y) { position_ = {x, y}; }
        void setPosition(Vector2 pos) { position_ = pos; }

        raylib::Vector2 getSize() const { return size_; }
        void setSize(float width, float height) { size_ = {width, height}; }
        void setSize(raylib::Vector2 size) { size_ = size; }

        float getRotation() const { return rotation_; }
        void setRotation(float rotation) { rotation_ = rotation; }

        raylib::Color getColor() const { return color_; }
        void setColor(raylib::Color color) { color_ = color; }

        // ============ 变换 ============
        void translate(float dx, float dy);
        void scale(float sx, float sy);

        // ============ 碰撞 ============
        virtual raylib::Rectangle getBounds() const;
        virtual bool checkCollision(const Engine::Sprite* other) const;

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
    private:
        bool is_flip_x_=false;
        bool is_flip_y_=false;
    protected:
        Ref<const RTexture>  paper2D_;//绘制的图片


        raylib::Vector2 position_;      // 位置
        raylib::Vector2 size_;          // 大小
        raylib::Vector2 scale_;         // 缩放
        float rotation_;        // 旋转角度（弧度）
        raylib::Color color_;           // 颜色

        friend class SpriteState;
    };
}



#endif //SUPERMARIOPROJECT_SPRITE_H