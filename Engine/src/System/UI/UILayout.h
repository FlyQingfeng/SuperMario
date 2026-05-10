#pragma once

#include "UIWidget.h"

namespace Engine::UI {
//布局控件
class UILayout : public UIWidget {
    DECLARE_WIDGET_TYPE(UILayout)
public:
    UILayout();
    
    void setPadding(int padding);
    void setSpacing(int spacing);
    int getPadding() const;
    int getSpacing() const;


    virtual void updateLayout() = 0;
    bool addChild(std::shared_ptr<UIWidget> child) override;
protected:
    int m_padding;
    int m_spacing;
};

//垂直布局
class UIVerticalLayout : public UILayout {
    DECLARE_WIDGET_TYPE(UIVerticalLayout)
public:
    UIVerticalLayout();
    UIVerticalLayout(const Vector2& position, const Vector2& size);
    
    void update(float deltaTime) override;
    void render() override;
    void updateLayout() override;
};
// 水平布局
class UIHorizontalLayout : public UILayout {
    DECLARE_WIDGET_TYPE(UIHorizontalLayout)
public:
    UIHorizontalLayout();
    UIHorizontalLayout(const Vector2& position, const Vector2& size);
    
    void update(float deltaTime) override;
    void render() override;
    void updateLayout() override;
};

} // namespace Engine::UI