#pragma once

#include "UIWidget.h"
#include <string>

namespace Engine::UI {

class UIInputField : public UIWidget {
    DECLARE_WIDGET_TYPE(UIInputField)
public:
    UIInputField();
    UIInputField(const Vector2& position, const Vector2& size);
    
    void setText(const std::string& text);
    void setPlaceholder(const std::string& placeholder);
    void setMaxLength(int maxLength);
    void setColors(Color background, Color text, Color cursor, Color placeholder);
    
    std::string getText() const;
    
    void update(float deltaTime) override;
    void render() override;
    void onMouseDown() override;
    void onMouseUp() override;

private:
    std::string m_text;
    std::string m_placeholder;
    int m_maxLength;
    int m_cursorPosition;
    bool m_hasFocus;
    float m_cursorBlinkTimer;
    bool m_cursorVisible;
    
    Color m_backgroundColor;
    Color m_textColor;
    Color m_cursorColor;
    Color m_placeholderColor;
    Font m_font;
};

class UISlider : public UIWidget {
public:
    UISlider();
    UISlider(const Vector2& position, float width, float minValue, float maxValue);
    
    void setValue(float value);
    void setRange(float minValue, float maxValue);
    void setStep(float step);
    void setColors(Color track, Color thumb, Color hoverThumb);
    
    float getValue() const;
    float getMinValue() const;
    float getMaxValue() const;
    
    void update(float deltaTime) override;
    void render() override;

private:
    float m_value;
    float m_minValue;
    float m_maxValue;
    float m_step;
    bool m_isDragging;
    
    Color m_trackColor;
    Color m_thumbColor;
    Color m_hoverThumbColor;
};

class UICheckBox : public UIWidget {
    DECLARE_WIDGET_TYPE(UICheckBox)
public:
    UICheckBox();
    UICheckBox(const std::string& label, const Vector2& position);
    
    void setChecked(bool checked);
    void setLabel(const std::string& label);
    void setColors(Color background, Color check, Color border);
    
    bool isChecked() const;
    std::string getLabel() const;
    
    void update(float deltaTime) override;
    void render() override;

private:
    bool m_checked;
    std::string m_label;
    
    Color m_backgroundColor;
    Color m_checkColor;
    Color m_borderColor;
    Font m_font;
};

} // namespace Engine::UI