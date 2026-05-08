//
// Created by Administrator on 2026/5/8.
//

#ifndef SUPERMARIOPROJECT_EVENTBUS_H
#define SUPERMARIOPROJECT_EVENTBUS_H
#include <iostream>
#include <vector>
#include <map>
#include <functional>
#include <memory>
#include <typeindex>

namespace Engine::System {
    //==================== 事件基类 ====================
    class Event {
    public:
        virtual ~Event() = default;
    };

    //==================== 事件总线 ====================
    class EventBus {
    public:
        using RawCallback = std::function<void(const Event &)>;

        static EventBus &instance() {
            static EventBus inst;
            return inst;
        }

        // 订阅：返回订阅标识，用于手动取消
        template<typename E>
        size_t subscribe(std::function<void(const E &)> cb) {
            auto wrapper = [cb = std::move(cb)](const Event &e) {
                cb(static_cast<const E &>(e));
            };
            auto &vec = delegates[typeid(E)];
            vec.push_back(std::move(wrapper));
            return vec.size() - 1; // 返回下标作为 ID
        }

        // 取消订阅（按事件类型 + ID）
        template<typename E>
        bool unsubscribe(size_t id) {
            auto it = delegates.find(typeid(E));
            if (it == delegates.end()) return false;
            auto &vec = it->second;
            if (id >= vec.size()) return false;
            // 置空即可（不破坏其他下标）
            vec[id] = nullptr;
            return true;
        }

        // 广播事件
        template<typename E>
        void broadcast(const E &evt) const {
            auto it = delegates.find(typeid(E));
            if (it == delegates.end()) return;
            for (const auto &cb: it->second) {
                if (cb) cb(evt);
            }
        }

        void clearAll() { delegates.clear(); }

    private:
        EventBus() = default;

        std::map<std::type_index, std::vector<RawCallback> > delegates;
    };

    //==================== 自动取消订阅助手（RAII） ====================
    class EventListener {
    public:
        template<typename E>
        using Callback = std::function<void(const E &)>;

        // 订阅并自动管理生命周期
        template<typename E>
        void subscribe(Callback<E> cb) {
            busIds[typeid(E)] = EventBus::instance().subscribe<E>(move(cb));
        }

        // 手动取消某个事件
        template<typename E>
        void unsubscribe() {
            auto it = busIds.find(typeid(E));
            if (it != busIds.end()) {
                EventBus::instance().unsubscribe<E>(it->second);
                busIds.erase(it);
            }
        }

        // 析构时自动取消所有订阅
        ~EventListener() {
            for (auto &p: busIds) {
                EventBus::instance().unsubscribe<Event>(p.second);
            }
        }

    private:
        std::map<std::type_index, size_t> busIds;
    };
}


#endif //SUPERMARIOPROJECT_EVENTBUS_H
