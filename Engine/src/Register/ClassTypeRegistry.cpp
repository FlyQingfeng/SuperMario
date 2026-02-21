//
// Created by Administrator on 2025/11/29.
//
#include "ClassTypeRegistry.h"

#include <iostream>
#include <unordered_map>
#include <mutex>
namespace Engine::game_object {
    namespace {
        GameObjectTypeId next_id = 1;
        std::unordered_map<std::string_view, GameObjectTypeId> name_to_id;
        std::mutex reg_mutex;
    }

    GameObjectTypeId registerType(std::string_view name) {
        std::lock_guard lock(reg_mutex);
        if (auto it = name_to_id.find(name); it != name_to_id.end()) {
            return it->second;
        }
        GameObjectTypeId id = next_id++;
        name_to_id[name] = id;
        return id;
    }
}

namespace Engine::game_object_component {
    namespace {
        GameObjectComponentTypeId next_id = 1;
        std::unordered_map<std::string_view, GameObjectComponentTypeId> name_to_id;
        std::mutex reg_mutex;
    }

    GameObjectComponentTypeId registerType(std::string_view name) {
        std::lock_guard lock(reg_mutex);\
        std::cout<< name << std::endl;
        if (auto it = name_to_id.find(name); it != name_to_id.end()) {
            return it->second;
        }
        GameObjectComponentTypeId id = next_id++;
        name_to_id[name] = id;
        return id;
    }
}