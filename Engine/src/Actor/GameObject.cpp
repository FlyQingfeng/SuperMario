// Engine/src/Core/GameObject.cpp
#include "GameObject.h"
#include "Scene/SceneBase.h"
#include <iostream>

#include "Component/Component.h"

namespace Engine {

GameObject::GameObject()
    : name_("")
    , active_(true)
    , markedForDestroy_(false)
{
#ifdef ENGINE_DEBUG
    // ENGINE_LOG_DEBUG("[GameObject] Created: {}", name_);
#endif
}


GameObject::~GameObject() {
#ifdef ENGINE_DEBUG
    // ENGINE_LOG_DEBUG("[GameObject] Destroyed: {}", name_);
#endif
}

void GameObject::setName(const std::string &name) {
    name_ = name;
}

// ============ 初始化 ============
bool GameObject::init() {
#ifdef ENGINE_DEBUG
    // ENGINE_LOG_DEBUG("[GameObject] Init: {}", name_);
#endif
    return true;
}

// ============ 更新 ============
void GameObject::update(float deltaTime) {
    if (!active_) return;
    updateComponents(deltaTime);
}

void GameObject::updateComponents(float deltaTime) {
    for (auto& component : components_) {
        if (!component.second->isActive()) continue;
        component.second->update(deltaTime);
    }
}

// ============ 渲染 ============
void GameObject::render() {
    if (!active_) return;
    renderComponents();
}

void GameObject::renderComponents() {
    for (auto& component : components_) {
        if (!component.second->isActive()) continue;
        component.second->render();
    }
}

// ============ 销毁 ============
void GameObject::destroy() {
    markedForDestroy_ = true;
#ifdef ENGINE_DEBUG
    // ENGINE_LOG_DEBUG("[GameObject] Destroy: %s", name_.c_str());
#endif
}

bool GameObject::addComponent(Ref<Engine::Component> component) {
    if (!component) return false;
    std::string type_name = component->getComponentTypeName().data();
    if (component_type_map_.find(type_name) != component_type_map_.end()) {
        component_type_map_[type_name]=std::vector<Ref<Component>>();
    }
    int index = component_type_map_[type_name].size();
    std::string component_name= type_name;
    if (index != 0) {
        component_name += std::to_string(index);
    }
    return addComponent(component_name, component);
}

bool GameObject::addComponent(std::string name, Ref<Engine::Component> component) {
    if (!component) return false;

    if (components_.find(name) != components_.end()) {
        return false;
    }
    component->setGameObject(this);
    if (!component->isInit()) {
        if (!component->init()) {
            return false;
        }
    }
    components_[name] = std::move(component);
    if (component_type_map_.find(name) != component_type_map_.end()) {
        component_type_map_[name]=std::vector<Ref<Component>>();
    }
    components_[name]->onAdd();
    component_type_map_[components_[name]->getComponentTypeName().data()].push_back(components_[name]);
#ifdef ENGINE_DEBUG
    ENGINE_LOG_DEBUG("{}({})添加{}({})组件成功", getTypeName(),name_, name, components_[name]->getComponentTypeName());
#endif

    return true;
}

void GameObject::removeComponent(const std::string &name) {
    if (components_.find(name) != components_.end()) {
        auto component = components_[name];
        component->onRemove();
        component->setGameObject(nullptr);
        components_.erase(name);
        component_type_map_[component->getComponentTypeName().data()].erase(std::find(component_type_map_[component->getComponentTypeName().data()].begin(), component_type_map_[component->getComponentTypeName().data()].end(), component));
    }
}

int GameObject::getComponentNum() {
    return components_.size();
}

Ref<Component> GameObject::getComponent(const std::string &name) {
    if (components_.find(name) != components_.end()) {
        return components_[name];
    }
    return nullptr;
}
} // namespace Engine