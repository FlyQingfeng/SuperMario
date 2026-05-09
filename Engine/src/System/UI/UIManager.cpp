#include "UIManager.h"

namespace Engine::UI {

UIManager::UIManager()
    : m_showDebugInfo(false) {}

UIManager& UIManager::getInstance() {
    static UIManager instance;
    return instance;
}

void UIManager::addWidget(std::shared_ptr<UIWidget> widget) {
    if (widget) {
        m_widgets.push_back(widget);
    }
}

void UIManager::removeWidget(std::shared_ptr<UIWidget> widget) {
    auto it = std::find(m_widgets.begin(), m_widgets.end(), widget);
    if (it != m_widgets.end()) {
        m_widgets.erase(it);
    }
}

void UIManager::clearWidgets() {
    m_widgets.clear();
}

void UIManager::update(float deltaTime) {
    for (auto& widget : m_widgets) {
        widget->update(deltaTime);
    }
}

void UIManager::render() {
    for (auto& widget : m_widgets) {
        widget->render();
    }
    
    if (m_showDebugInfo) {
        drawDebugInfo();
    }
}

std::shared_ptr<UIWidget> UIManager::findWidget(const std::string& name) const {
    return nullptr;
}

void UIManager::setFocusedWidget(std::shared_ptr<UIWidget> widget) {
    m_focusedWidget = widget;
}

std::shared_ptr<UIWidget> UIManager::getFocusedWidget() const {
    return m_focusedWidget.lock();
}

void UIManager::drawDebugInfo() {
    DrawText(("UI Widgets: " + std::to_string(m_widgets.size())).c_str(), 10, 10, 20, WHITE);
}

} // namespace Engine::UI