//
// Created by Administrator on 2025/11/27.
//

#include "AssetManager.h"

Engine::AssetManager * Engine::AssetManager::instancePtr=nullptr;
Engine::AssetManager::AssetManager() {
    instancePtr= this;
}

Engine::AssetManager::~AssetManager() {
}
