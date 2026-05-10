#include "UIWidget.h"

#include "Logger.h"

namespace Engine::UI {

UIWidget::UIWidget()
    : m_position({0, 0}),
      m_anchor_position({0, 0}),
      m_size({0, 0}),
      m_visible(true),
      m_enabled(true),
      m_hasFocus(false),
      m_state(WidgetState::NORMAL),
      m_alignment(Alignment::TOP_LEFT) {
    updateAnchorPosition();
}

void UIWidget::update(float deltaTime) {
    if (!m_visible || !m_enabled) return;

    Vector2 mousePos = GetMousePosition();
    bool contains = containsPoint(mousePos);
    
    if (contains && m_state == WidgetState::NORMAL) {
        onMouseEnter();
    } else if (!contains && m_state == WidgetState::HOVER) {
        onMouseLeave();
    }

    for (auto& child : m_children) {
        child->update(deltaTime);
    }
}

void UIWidget::render() {
    if (!m_visible) return;

    for (auto& child : m_children) {
        child->render();
    }

#ifdef ENGINE_DEBUG
    DrawRectangleLinesEx(Rectangle{m_position.x, m_position.y, m_size.x, m_size.y},1,RED);
#endif

}

void UIWidget::setAlignment(const Alignment &alignment) {
    m_alignment = alignment;
    updateAnchorPosition();
}

void UIWidget::setPosition(const Vector2& position) {
    m_position = position;
    updateAnchorPosition();
}

void UIWidget::setSize(const Vector2& size) {
    m_size = size;
    updateAnchorPosition();
}

void UIWidget::setVisible(bool visible) {
    m_visible = visible;
}

void UIWidget::setEnabled(bool enabled) {
    m_enabled = enabled;
}

void UIWidget::setParent(std::shared_ptr<UIWidget> parent) {
    m_parent = parent;
}

void UIWidget::addChild(std::shared_ptr<UIWidget> child) {
    if (child) {
        if (child == shared_from_this()) { //不能添加自己
            ENGINE_LOG_ERROR("不能添加自己控件为自己的子项")
            return;
        }
        if (child->getParent() == shared_from_this()) { //已经是子项
            ENGINE_LOG_ERROR("已经是子项")
            return;
        }
        if (child->getParent()) { //移除子节点
            child->getParent()->removeChild(child);
        }
        child->setParent(shared_from_this());
        m_children.push_back(child);
    }
}

void UIWidget::removeChild(std::shared_ptr<UIWidget> child) {
    auto it = std::find(m_children.begin(), m_children.end(), child);
    if (it != m_children.end()) {
        (*it)->setParent(nullptr);
        m_children.erase(it);
    }
}

Vector2 UIWidget::getPosition() const {
    return m_position;
}

Vector2 UIWidget::getAnchorPosition() const {
    return m_anchor_position;
}

Vector2 UIWidget::getSize() const {
    return m_size;
}

bool UIWidget::isVisible() const {
    return m_visible;
}

bool UIWidget::isEnabled() const {
    return m_enabled;
}

std::shared_ptr<UIWidget> UIWidget::getParent() const {
    return m_parent.lock();
}

const std::vector<std::shared_ptr<UIWidget>>& UIWidget::getChildren() const {
    return m_children;
}

bool UIWidget::containsPoint(Vector2 point) const {
    return point.x >= m_position.x && point.x <= m_position.x + m_size.x &&
           point.y >= m_position.y && point.y <= m_position.y + m_size.y;
}

void UIWidget::onMouseEnter() {
    m_state = WidgetState::HOVER;
}

void UIWidget::onMouseLeave() {
    m_state = WidgetState::NORMAL;
}

void UIWidget::onMouseDown() {
    if (m_enabled) {
        m_state = WidgetState::PRESSED;
    }
}

void UIWidget::onMouseUp() {
    if (m_enabled) {
        Vector2 mousePos = GetMousePosition();
        m_state = containsPoint(mousePos) ? WidgetState::HOVER : WidgetState::NORMAL;
    }
}

void UIWidget::onFocus() {
    m_hasFocus = true;
}

void UIWidget::onBlur() {
    m_hasFocus = false;
}

void UIWidget::updateAnchorPosition() {
    switch (m_alignment) {
        case Alignment::TOP_LEFT:
            m_anchor_position.x = m_position.x;
            m_anchor_position.y = m_position.y;
            break;
        case Alignment::TOP_CENTER:
            m_anchor_position.x = m_position.x + m_size.x / 2;
            m_anchor_position.y = m_position.y;
            break;
        case Alignment::TOP_RIGHT:
            m_anchor_position.x = m_position.x + m_size.x;
            m_anchor_position.y = m_position.y;
            break;
        case Alignment::MIDDLE_LEFT:
            m_anchor_position.x = m_position.x;
            m_anchor_position.y = m_position.y + m_size.y / 2;
            break;
        case Alignment::MIDDLE_CENTER:
            m_anchor_position.x = m_position.x + m_size.x / 2;
            m_anchor_position.y = m_position.y + m_size.y / 2;
            break;
        case Alignment::MIDDLE_RIGHT:
            m_anchor_position.x = m_position.x + m_size.x;
            m_anchor_position.y = m_position.y + m_size.y / 2;
            break;
        case Alignment::BOTTOM_LEFT:
            m_anchor_position.x = m_position.x;
            m_anchor_position.y = m_position.y + m_size.y;
            break;
        case Alignment::BOTTOM_CENTER:
            m_anchor_position.x = m_position.x + m_size.x / 2;
            m_anchor_position.y = m_position.y + m_size.y;
            break;
        case Alignment::BOTTOM_RIGHT:
            m_anchor_position.x = m_position.x + m_size.x;
            m_anchor_position.y = m_position.y + m_size.y;
            break;
    }
}

} // namespace Engine::UI
