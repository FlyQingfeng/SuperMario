//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIOPROJECT_UTIL_H
#define SUPERMARIOPROJECT_UTIL_H
#include <memory>

#include "Actor/GameObject.h"

namespace Engine {
    class Util {
    public:
        // 碰撞方向枚举
        enum class CollisionDirection {
            NONE,
            TOP,
            BOTTOM,
            LEFT,
            RIGHT
        };


        template<class T>
        static std::shared_ptr<T> GameObjectCast(Engine::GameObjectPtr gameObject) {
            static_assert(T::getStaticTypeName() != "GameObject", "T 不能是 GameObject ");
            if (!gameObject) {
                return nullptr;
            }
            // 类型检测
            if (gameObject->getTypeName() != T::getStaticTypeName()) {
                return nullptr;
            }
            return std::move(std::dynamic_pointer_cast<T>(gameObject));
        }

        // 计算碰撞分离量和方向
        static CollisionDirection calculateCollisionResponse(RRectangle a, RRectangle b,
                                                             float& penetrationX, float& penetrationY) {
            // 计算中心点
            float aCenterX = a.x + a.width / 2;
            float aCenterY = a.y + a.height / 2;
            float bCenterX = b.x + b.width / 2;
            float bCenterY = b.y + b.height / 2;

            // 计算重叠
            float dx = (bCenterX - aCenterX);
            float dy = (bCenterY - aCenterY);

            float overlapX = (a.width / 2 + b.width / 2) - abs(dx);
            float overlapY = (a.height / 2 + b.height / 2) - abs(dy);

            penetrationX = overlapX;
            penetrationY = overlapY;

            // 确定碰撞方向（选择重叠最小的轴）
            if (overlapX < overlapY) {
                // dx > 0 表示 other 在玩家右边，玩家撞到了 other 的左侧，即玩家的右侧碰撞
                // dx < 0 表示 other 在玩家左边，玩家撞到了 other 的右侧，即玩家的左侧碰撞
                return (dx > 0) ? CollisionDirection::RIGHT : CollisionDirection::LEFT;
            } else {
                // dy > 0 表示 other 在玩家下方，玩家撞到了 other 的顶部，即玩家的底部碰撞
                // dy < 0 表示 other 在玩家上方，玩家撞到了 other 的底部，即玩家的顶部碰撞
                return (dy > 0) ? CollisionDirection::BOTTOM : CollisionDirection::TOP;
            }
        }
    };

    class Timer
    {
    public:
        Timer();
        ~Timer();
        void start(int interval, std::function<void(void)> func, bool loop);
        void stop();

    private:
        std::thread thread_;
        bool b_running_= false;

    };
}



#endif //SUPERMARIOPROJECT_UTIL_H