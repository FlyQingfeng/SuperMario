#pragma once

#include "UIWidget.h"
#include <memory>
#include <vector>
#include <string>

namespace Engine::UI {

class UIManager {
public:
    static UIManager& getInstance();
    
    void addWidget(std::shared_ptr<UIWidget> widget);
    void removeWidget(std::shared_ptr<UIWidget> widget);
    void clearWidgets();
    
    void update(float deltaTime);
    void render();
    
    std::shared_ptr<UIWidget> findWidget(const std::string& name) const;
    
    void setFocusedWidget(std::shared_ptr<UIWidget> widget);
    std::shared_ptr<UIWidget> getFocusedWidget() const;
    
    void drawDebugInfo();

    void showDebugInfo(bool show);
private:
    UIManager();
    ~UIManager() = default;
    
    UIManager(const UIManager&) = delete;
    UIManager& operator=(const UIManager&) = delete;
    
    std::vector<std::shared_ptr<UIWidget>> m_widgets;
    bool m_needClear = false; //标记是否需要清空
    std::weak_ptr<UIWidget> m_focusedWidget;
    bool m_showDebugInfo;
};

} // namespace Engine::UI