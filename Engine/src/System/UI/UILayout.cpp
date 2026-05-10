#include "UILayout.h"

namespace Engine::UI {

UILayout::UILayout()
    : m_padding(4),
      m_spacing(4) {}

void UILayout::setPadding(int padding) {
    m_padding = padding;
}

void UILayout::setSpacing(int spacing) {
    m_spacing = spacing;
}

int UILayout::getPadding() const {
    return m_padding;
}

int UILayout::getSpacing() const {
    return m_spacing;
}

bool UILayout::addChild(std::shared_ptr<UIWidget> child) {
    auto b = UIWidget::addChild(child);
    updateLayout();
    return b;
}

UIVerticalLayout::UIVerticalLayout() : UILayout() {}

UIVerticalLayout::UIVerticalLayout(const Vector2& position, const Vector2& size) : UILayout() {
    m_position = position;
    m_size = size;
}

void UIVerticalLayout::update(float deltaTime) {
    UIWidget::update(deltaTime);
}

void UIVerticalLayout::render() {
    UIWidget::render();
}

void UIVerticalLayout::updateLayout() {
    float currentY = m_position.y + m_padding;
    
    for (auto& child : m_children) {
        if (!child->isVisible()) continue;
        
        Vector2 childPos = {m_position.x + m_padding, currentY};
        child->setPosition(childPos);
        
        Vector2 childSize = child->getSize();
        if (childSize.x == 0) {
            child->setSize({m_size.x - m_padding * 2, childSize.y});
        }
        
        currentY += child->getSize().y + m_spacing;
    }
}

UIHorizontalLayout::UIHorizontalLayout() : UILayout() {}

UIHorizontalLayout::UIHorizontalLayout(const Vector2& position, const Vector2& size) : UILayout() {
    m_position = position;
    m_size = size;
}

void UIHorizontalLayout::update(float deltaTime) {
    UIWidget::update(deltaTime);
}

void UIHorizontalLayout::render() {
    UIWidget::render();
}

void UIHorizontalLayout::updateLayout() {
    float currentX = m_position.x + m_padding;
    
    for (auto& child : m_children) {
        if (!child->isVisible()) continue;
        
        Vector2 childPos = {currentX, m_position.y + m_padding};
        child->setPosition(childPos);
        
        Vector2 childSize = child->getSize();
        if (childSize.y == 0) {
            child->setSize({childSize.x, m_size.y - m_padding * 2});
        }
        
        currentX += child->getSize().x + m_spacing;
    }
}

} // namespace Engine::UI