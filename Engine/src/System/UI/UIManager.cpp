#include "UIManager.h"

#include "Logger.h"

namespace Engine::UI {

UIManager::UIManager()
    : m_showDebugInfo(false) {}

UIManager& UIManager::getInstance() {
    static UIManager instance;
    return instance;
}

void UIManager::addWidget(std::shared_ptr<UIWidget> widget) {
    if (widget) {
        auto it = std::find(m_widgets.begin(), m_widgets.end(), widget);
        if (it != m_widgets.end()) {
            return;
        }
        if (widget->getParent()) {
            widget->getParent()->removeChild(widget);
        }
        int index = getUITypeCount(widget->Type.data());
        if (index == 0) {
            m_ui_type[widget->Type.data()]=++index;
        }
        m_ui_type[widget->Type.data()]++;
        if (widget->getName().empty()) {
            std::string name = std::string(widget->Type.data()) + "_" + std::to_string(index);
            widget->setName(name);
        }

        m_widgets.push_back(widget);
        ENGINE_LOG_DEBUG("add widget")
    }
}

void UIManager::removeWidget(std::shared_ptr<UIWidget> widget) {
    auto it = std::find(m_widgets.begin(), m_widgets.end(), widget);
    if (it != m_widgets.end()) {
        m_widgets.erase(it);
    }
}

void UIManager::clearWidgets() {
    m_needClear = true;
}

void UIManager::update(float deltaTime) {
    for (auto& widget : m_widgets) {
        widget->update(deltaTime);
    }
    if (m_needClear) {
        m_widgets.clear();
        m_needClear = false;
    }
}

void UIManager::render() {

    if (!m_widgets.empty()) {
        for (auto& widget : m_widgets) {
            widget->render();
        }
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

void UIManager::showDebugInfo(bool show) {
    m_showDebugInfo = show;
}

int UIManager::getUITypeCount(std::string type) {
    if (m_ui_type.find(type) != m_ui_type.end()) {
        return m_ui_type[type];
    }
    return 0;
}
} // namespace Engine::UI
