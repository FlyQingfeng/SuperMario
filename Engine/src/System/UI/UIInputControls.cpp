#include "UIInputControls.h"
#include <algorithm>

namespace Engine::UI {

UIInputField::UIInputField()
    : m_text(""),
      m_placeholder("Enter text..."),
      m_maxLength(256),
      m_cursorPosition(0),
      m_hasFocus(false),
      m_cursorBlinkTimer(0),
      m_cursorVisible(true),
      m_backgroundColor({44, 44, 44, 255}),
      m_textColor(WHITE),
      m_cursorColor(WHITE),
      m_placeholderColor({100, 100, 100, 255}),
      m_font(GetFontDefault()) {
    m_size = {200, 30};
}

UIInputField::UIInputField(const Vector2& position, const Vector2& size)
    : m_text(""),
      m_placeholder("Enter text..."),
      m_maxLength(256),
      m_cursorPosition(0),
      m_hasFocus(false),
      m_cursorBlinkTimer(0),
      m_cursorVisible(true),
      m_backgroundColor({44, 44, 44, 255}),
      m_textColor(WHITE),
      m_cursorColor(WHITE),
      m_placeholderColor({100, 100, 100, 255}),
      m_font(GetFontDefault()) {
    m_position = position;
    m_size = size;
}

void UIInputField::setText(const std::string& text) {
    m_text = text.substr(0, m_maxLength);
    m_cursorPosition = static_cast<int>(m_text.length());
}

void UIInputField::setPlaceholder(const std::string& placeholder) {
    m_placeholder = placeholder;
}

void UIInputField::setMaxLength(int maxLength) {
    m_maxLength = maxLength;
    if (m_text.length() > static_cast<size_t>(m_maxLength)) {
        m_text = m_text.substr(0, m_maxLength);
    }
}

void UIInputField::setColors(Color background, Color text, Color cursor, Color placeholder) {
    m_backgroundColor = background;
    m_textColor = text;
    m_cursorColor = cursor;
    m_placeholderColor = placeholder;
}

std::string UIInputField::getText() const {
    return m_text;
}

void UIInputField::update(float deltaTime) {
    UIWidget::update(deltaTime);
    
    if (!m_enabled || !m_visible) return;
    
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (containsPoint(GetMousePosition())) {
            m_hasFocus = true;
        } else {
            m_hasFocus = false;
        }
    }
    
    if (m_hasFocus) {
        m_cursorBlinkTimer += deltaTime;
        if (m_cursorBlinkTimer >= 0.5f) {
            m_cursorVisible = !m_cursorVisible;
            m_cursorBlinkTimer = 0;
        }
        
        int key = GetCharPressed();
        while (key > 0) {
            if (key >= 32 && key <= 126 && m_text.length() < static_cast<size_t>(m_maxLength)) {
                m_text.insert(m_cursorPosition, 1, static_cast<char>(key));
                m_cursorPosition++;
            }
            key = GetCharPressed();
        }
        
        if (IsKeyPressed(KEY_BACKSPACE) && m_cursorPosition > 0) {
            m_text.erase(m_cursorPosition - 1, 1);
            m_cursorPosition--;
        }
        
        if (IsKeyPressed(KEY_DELETE) && m_cursorPosition < static_cast<int>(m_text.length())) {
            m_text.erase(m_cursorPosition, 1);
        }
        
        if (IsKeyPressed(KEY_LEFT) && m_cursorPosition > 0) {
            m_cursorPosition--;
        }
        
        if (IsKeyPressed(KEY_RIGHT) && m_cursorPosition < static_cast<int>(m_text.length())) {
            m_cursorPosition++;
        }
    }
}

void UIInputField::render() {
    UIWidget::render();
    if (!m_visible) return;
    
    Rectangle rect = {m_position.x, m_position.y, m_size.x, m_size.y};
    DrawRectangleRounded(rect, 0.2f, 2, m_backgroundColor);
    
    if (m_hasFocus) {
        DrawRectangleLinesEx(rect, 2, {100, 150, 255, 255});
    }
    
    std::string displayText = m_text.empty() ? m_placeholder : m_text;
    Color displayColor = m_text.empty() ? m_placeholderColor : m_textColor;
    
    Vector2 textPos = {m_position.x + 8, m_position.y + (m_size.y - 14) / 2};
    DrawTextEx(m_font, displayText.c_str(), textPos, 14, 1.0f, displayColor);
    
    if (m_hasFocus && m_cursorVisible && !m_text.empty()) {
        std::string beforeCursor = m_text.substr(0, m_cursorPosition);
        float cursorX = m_position.x + 8 + MeasureText(beforeCursor.c_str(), 14);
        DrawRectangle(cursorX, m_position.y + 4, 2, m_size.y - 8, m_cursorColor);
    }
}

void UIInputField::onMouseDown() {
    UIWidget::onMouseDown();
}

void UIInputField::onMouseUp() {
    UIWidget::onMouseUp();
}

UISlider::UISlider()
    : m_value(0),
      m_minValue(0),
      m_maxValue(100),
      m_step(1),
      m_isDragging(false),
      m_trackColor({66, 66, 66, 255}),
      m_thumbColor({100, 150, 255, 255}),
      m_hoverThumbColor({120, 170, 255, 255}) {
    m_size = {200, 12};
}

UISlider::UISlider(const Vector2& position, float width, float minValue, float maxValue)
    : m_value((minValue + maxValue) / 2),
      m_minValue(minValue),
      m_maxValue(maxValue),
      m_step(1),
      m_isDragging(false),
      m_trackColor({66, 66, 66, 255}),
      m_thumbColor({100, 150, 255, 255}),
      m_hoverThumbColor({120, 170, 255, 255}) {
    m_position = position;
    m_size = {width, 12};
}

void UISlider::setValue(float value) {
    m_value = std::max(m_minValue, std::min(m_maxValue, value));
}

void UISlider::setRange(float minValue, float maxValue) {
    m_minValue = minValue;
    m_maxValue = maxValue;
    m_value = std::max(m_minValue, std::min(m_maxValue, m_value));
}

void UISlider::setStep(float step) {
    m_step = step;
}

void UISlider::setColors(Color track, Color thumb, Color hoverThumb) {
    m_trackColor = track;
    m_thumbColor = thumb;
    m_hoverThumbColor = hoverThumb;
}

float UISlider::getValue() const {
    return m_value;
}

float UISlider::getMinValue() const {
    return m_minValue;
}

float UISlider::getMaxValue() const {
    return m_maxValue;
}

void UISlider::update(float deltaTime) {
    UIWidget::update(deltaTime);
    
    if (!m_enabled || !m_visible) return;
    
    Vector2 mousePos = GetMousePosition();
    
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && containsPoint(mousePos)) {
        m_isDragging = true;
    }
    
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        m_isDragging = false;
    }
    
    if (m_isDragging) {
        float normalized = (mousePos.x - m_position.x) / m_size.x;
        normalized = std::max(0.0f, std::min(1.0f, normalized));
        float rawValue = m_minValue + normalized * (m_maxValue - m_minValue);
        
        if (m_step > 0) {
            rawValue = std::round(rawValue / m_step) * m_step;
        }
        
        m_value = std::max(m_minValue, std::min(m_maxValue, rawValue));
    }
    
    if (containsPoint(GetMousePosition()) && !m_isDragging) {
        m_state = WidgetState::HOVER;
    } else if (!containsPoint(GetMousePosition()) && !m_isDragging) {
        m_state = WidgetState::NORMAL;
    }
}

void UISlider::render() {
    UIWidget::render();
    if (!m_visible) return;
    
    Rectangle trackRect = {m_position.x, m_position.y + m_size.y / 2 - 3, m_size.x, 6};
    DrawRectangleRounded(trackRect, 3, 2, m_trackColor);
    
    float normalizedValue = (m_value - m_minValue) / (m_maxValue - m_minValue);
    float thumbX = m_position.x + normalizedValue * m_size.x;
    Rectangle thumbRect = {thumbX - 8, m_position.y - 4, 16, m_size.y + 8};
    
    Color thumbColor = m_isDragging ? m_hoverThumbColor : 
                       (m_state == WidgetState::HOVER ? m_hoverThumbColor : m_thumbColor);
    DrawRectangleRounded(thumbRect, 0.5f, 2, thumbColor);
}

UICheckBox::UICheckBox()
    : m_checked(false),
      m_label(""),
      m_backgroundColor({44, 44, 44, 255}),
      m_checkColor({100, 150, 255, 255}),
      m_borderColor({88, 88, 88, 255}),
      m_font(GetFontDefault()) {
    m_size = {20, 20};
}

UICheckBox::UICheckBox(const std::string& label, const Vector2& position)
    : m_checked(false),
      m_label(label),
      m_backgroundColor({44, 44, 44, 255}),
      m_checkColor({100, 150, 255, 255}),
      m_borderColor({88, 88, 88, 255}),
      m_font(GetFontDefault()) {
    m_position = position;
    m_size = {20, 20};
}

void UICheckBox::setChecked(bool checked) {
    m_checked = checked;
}

void UICheckBox::setLabel(const std::string& label) {
    m_label = label;
}

void UICheckBox::setColors(Color background, Color check, Color border) {
    m_backgroundColor = background;
    m_checkColor = check;
    m_borderColor = border;
}

bool UICheckBox::isChecked() const {
    return m_checked;
}

std::string UICheckBox::getLabel() const {
    return m_label;
}

void UICheckBox::update(float deltaTime) {
    UIWidget::update(deltaTime);
    
    if (!m_enabled || !m_visible) return;
    
    Vector2 mousePos = GetMousePosition();
    Rectangle clickArea = {m_position.x, m_position.y, m_size.x + 8 + MeasureText(m_label.c_str(), 14), m_size.y};
    
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && 
        mousePos.x >= clickArea.x && mousePos.x <= clickArea.x + clickArea.width &&
        mousePos.y >= clickArea.y && mousePos.y <= clickArea.y + clickArea.height) {
        m_checked = !m_checked;
    }
}

void UICheckBox::render() {
    UIWidget::render();
    if (!m_visible) return;
    
    Rectangle boxRect = {m_position.x, m_position.y, m_size.x, m_size.y};
    DrawRectangleRounded(boxRect, 0.2f, 2, m_backgroundColor);
    DrawRectangleLinesEx(boxRect, 2, m_borderColor);
    
    if (m_checked) {
        float checkSize = m_size.x * 0.6f;
        float offset = (m_size.x - checkSize) / 2;
        DrawRectangle(m_position.x + offset + 2, m_position.y + offset + 2, checkSize - 4, checkSize - 4, m_checkColor);
    }
    
    if (!m_label.empty()) {
        Vector2 textPos = {m_position.x + m_size.x + 8, m_position.y + (m_size.y - 14) / 2};
        DrawTextEx(m_font, m_label.c_str(), textPos, 14, 1.0f, WHITE);
    }
}

} // namespace Engine::UI