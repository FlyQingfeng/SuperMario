#include "UIWidget.h"

namespace Engine::UI {

UIWidget::UIWidget()
    : m_position({0, 0}),
      m_size({0, 0}),
      m_visible(true),
      m_enabled(true),
      m_hasFocus(false),
      m_state(WidgetState::NORMAL) {}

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
}

void UIWidget::setPosition(const Vector2& position) {
    m_position = position;
}

void UIWidget::setSize(const Vector2& size) {
    m_size = size;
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

} // namespace Engine::UI