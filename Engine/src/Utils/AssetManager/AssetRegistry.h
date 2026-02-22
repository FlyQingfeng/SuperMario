
#ifndef ENGINE_ASSETREGISTRY_H
#define ENGINE_ASSETREGISTRY_H
#include <unordered_map>
#include "Logger.h"

namespace Engine {
    template<class T>
    class AssetRegistry {
        virtual Ref<T> loadAsset(const std::string &name,const std::string& custom_path="") = 0;
    public:
        [[nodiscard]] bool hasAsset(const std::string &name) const {
            auto it = registry.find(name);
            if (it != registry.end()) {
                return !it->second.expired();
            }
            return false;
        };

        void remove(const std::string &name) {
            if (hasAsset(name)) {
                registry[name] = Ref<T>();
            }
        }
        Ref<T> get(const std::string &name,const std::string& custom_path="") {
            if (hasAsset(name)) {
                std::weak_ptr<T> ref = registry.at(name);
                ENGINE_LOG_DEBUG("加载资源缓存:{}", name)
                return ref.lock();
            }

            Ref<T> asset = loadAsset(name,custom_path);
            if (asset != nullptr) {
                ENGINE_LOG_DEBUG("首次加载资源:{}", name)
                registry[name] = asset;
            }

            return asset;
        };

        virtual ~AssetRegistry() = default;
    protected:
        std::unordered_map<std::string, std::weak_ptr<T>> registry;
    };
}
#endif //NEWCRAFT_ASSETREGISTRY_H