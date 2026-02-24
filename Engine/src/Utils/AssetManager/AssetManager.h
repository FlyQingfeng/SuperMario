//
// Created by Administrator on 2025/11/27.
//

#ifndef ENGINE_ASSETMANAGER_H
#define ENGINE_ASSETMANAGER_H

#include <string>

#include "DefType.h"
#include "../../../libs/raylib-cpp/include/raylib-cpp.hpp"
#include "TextureRegistry.h"
namespace Engine {
    //资源管理类
    class AssetManager {
    private:
        static AssetManager *instancePtr;
        TextureRegistry textureRegistry;
    public:
        static AssetManager &instance() {
            if (instancePtr == nullptr) {
                instancePtr = new AssetManager();
            }
            return *instancePtr;
        };
        AssetManager();
        ~AssetManager();


        //加载纹理
        Ref<const RTexture> loadTexture(const std::string &name,const std::string& custom_path="") { return textureRegistry.get(name,custom_path); };
        //卸载纹理
        void removeTextureFromRegistry(const std::string &name) { textureRegistry.remove(name); }

    };

}


#endif //NEWCRAFT_ASSETMANAGER_H