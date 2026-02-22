//
// Created by Administrator on 2026/2/21.
//

#ifndef SUPERMARIOPROJECT_SPRITE_H
#define SUPERMARIOPROJECT_SPRITE_H
#include "GameObject.h"

namespace Engine {
    class Sprite : public GameObject{
        DECLARE_GAMEOBJECT_CLASS(Sprite)
        REGISTER_CLASS_5_ARGS(GameObject, Sprite, Vector2, Vector2, Vector2, float, Color)
    public:

        bool init() override;

        void update(float deltaTime) override;

        void render() override;

        void destroy() override;

        ~Sprite() override;

        // ============  getter/setter ============
        Vector2 getPosition() const { return position_; }
        void setPosition(float x, float y) { position_ = {x, y}; }
        void setPosition(Vector2 pos) { position_ = pos; }

        Vector2 getSize() const { return size_; }
        void setSize(float width, float height) { size_ = {width, height}; }
        void setSize(Vector2 size) { size_ = size; }

        float getRotation() const { return rotation_; }
        void setRotation(float rotation) { rotation_ = rotation; }

        Color getColor() const { return color_; }
        void setColor(Color color) { color_ = color; }

        // ============ 变换 ============
        void translate(float dx, float dy);
        void scale(float sx, float sy);

        // ============ 碰撞 ============
        virtual Rectangle getBounds() const;
        virtual bool checkCollision(const Engine::Sprite* other) const;

        // Sprite();
        Sprite(Vector2 pos ={0,0}, Vector2 size={0,0}, Vector2 scale={1,1}, float rotation=0,Color color=WHITE);

        virtual Texture loadPaper2D();
    protected:
        Texture paper2D_;//绘制的图片
        Texture spriteSheet_;// 精灵表


        Vector2 position_;      // 位置
        Vector2 size_;          // 大小
        Vector2 scale_;         // 缩放
        float rotation_;        // 旋转角度（弧度）
        Color color_;           // 颜色

        friend class SpriteState;
    };
}



#endif //SUPERMARIOPROJECT_SPRITE_H