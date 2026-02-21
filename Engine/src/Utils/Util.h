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