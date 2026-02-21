//
// Created by Administrator on 2025/11/29.
//

#ifndef NEWCRAFT_TYPEREGISTRY_H
#define NEWCRAFT_TYPEREGISTRY_H
#include <string_view>
#include <cstdint>

namespace Engine::game_object {

using GameObjectTypeId = uint32_t;
GameObjectTypeId registerType(std::string_view name);
// 自动注册类型的自增id模板函数
template<typename T>
GameObjectTypeId getGameObjectRegisteredTypeId() {
    static GameObjectTypeId id = registerType(T::getStaticTypeName());
    return id;
}

}



namespace Engine::game_object_component {
    using GameObjectComponentTypeId = uint32_t;
    GameObjectComponentTypeId registerType(std::string_view name);
    // 自动注册类型的自增id模板函数
    template<typename T>
    GameObjectComponentTypeId getGameObjectComponentRegisteredTypeId() {
        static GameObjectComponentTypeId id = registerType(T::getComponentStaticTypeName());
        return id;
    }

}

#endif //NEWCRAFT_TYPEREGISTRY_H