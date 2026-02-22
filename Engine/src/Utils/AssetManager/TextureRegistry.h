//
// Created by Administrator on 2025/11/29.
//

#ifndef ENGINE_TEXTUREREGISTRY_H
#define ENGINE_TEXTUREREGISTRY_H

#include "AssetRegistry.h"
namespace  Engine {
    class TextureRegistry : public AssetRegistry<const Texture> {
        Ref<const Texture> loadAsset(const std::string &name,const std::string& custom_path) override {
            std::string path= std::string(ENGINE_RESOURCES_PATH) +   "/"+ name;//name 要包含后缀
            if (!custom_path.empty()) {
                path = custom_path + "/" + name;
            }
            Image image = LoadImage(path.c_str());
            Texture texture = LoadTextureFromImage(image);
            return std::make_shared<Texture>(texture);
        }
    };
}


#endif //NEWCRAFT_TEXTUREREGISTRY_H