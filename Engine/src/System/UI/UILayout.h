#pragma once

#include "UIWidget.h"

namespace Engine::UI {

class UILayout : public UIWidget {
public:
    UILayout();
    
    void setPadding(int padding);
    void setSpacing(int spacing);
    int getPadding() const;
    int getSpacing() const;
    
    virtual void updateLayout() = 0;

protected:
    int m_padding;
    int m_spacing;
};

class UIVerticalLayout : public UILayout {
public:
    UIVerticalLayout();
    UIVerticalLayout(const Vector2& position, const Vector2& size);
    
    void update(float deltaTime) override;
    void render() override;
    void updateLayout() override;
};

class UIHorizontalLayout : public UILayout {
public:
    UIHorizontalLayout();
    UIHorizontalLayout(const Vector2& position, const Vector2& size);
    
    void update(float deltaTime) override;
    void render() override;
    void updateLayout() override;
};

} // namespace Engine::UI