//
// Created by Administrator on 2026/2/21.
//

#ifndef SUPERMARIOPROJECT_COMMONENTBASE_H
#define SUPERMARIOPROJECT_COMMONENTBASE_H
#include <string_view>

#include  "Register/ClassTypeRegistry.h"

namespace Engine {
    class Component {
    public:
        virtual std::string_view getComponentTypeName() const {
            return getComponentStaticTypeName();
        }
        virtual unsigned int getComponentTypeId() const {
            return getComponentStaticTypeId();
        }
        static constexpr std::string_view getComponentStaticTypeName() {
            return "Component";
        }
        static unsigned int getComponentStaticTypeId() {
            return game_object_component::getGameObjectComponentRegisteredTypeId<Component>();
        }
    public:
        Component()=default;

        virtual bool init();
        virtual void update(float deltaTime);
        virtual void render();
        virtual void destroy();
    };


    #define DECLARE_GAMEOBJECT_COMPONENT_CLASS(ClassName) \
    public: \
        static constexpr std::string_view getComponentStaticTypeName() { return #ClassName; } \
        std::string_view getComponentTypeName() const override { return #ClassName; } \
        unsigned int getComponentTypeId() const override { return getComponentStaticTypeId();}\
        static unsigned int getComponentStaticTypeId() { \
            return ::Engine::game_object_component::getGameObjectComponentRegisteredTypeId<ClassName>(); \
        }
}



#endif //SUPERMARIOPROJECT_COMMONENTBASE_H