#include "UIBaseControls.h"

#include "Logger.h"

namespace Engine::UI {

UIText::UIText()
    : m_text(""),
      m_fontSize(14),
      m_color(WHITE),
      m_font(GetFontDefault()) {}

UIText::UIText(const std::string& text, const Vector2& position)
    : m_text(text),
      m_fontSize(14),
      m_color(WHITE),
      m_font(GetFontDefault()) {
    m_position = position;
    Vector2 textSize = MeasureTextEx(m_font, text.c_str(), m_fontSize, 1.0f);
    m_size = textSize;
}

UIText::UIText(const std::string& text, const Vector2& position, int fontSize, Color color)
    : m_text(text),
      m_fontSize(fontSize),
      m_color(color),
      m_font(GetFontDefault()) {
    m_position = position;
    Vector2 textSize = MeasureTextEx(m_font, text.c_str(), m_fontSize, 1.0f);
    m_size = textSize;
}

void UIText::setText(const std::string& text) {
    m_text = text;
    Vector2 textSize = MeasureTextEx(m_font, text.c_str(), m_fontSize, 1.0f);
    m_size = textSize;
}

void UIText::setFontSize(int fontSize) {
    m_fontSize = fontSize;
    Vector2 textSize = MeasureTextEx(m_font, m_text.c_str(), m_fontSize, 1.0f);
    m_size = textSize;
}

void UIText::setColor(Color color) {
    m_color = color;
}

void UIText::setFont(Font font) {
    m_font = font;
}

std::string UIText::getText() const {
    return m_text;
}

int UIText::getFontSize() const {
    return m_fontSize;
}

Color UIText::getColor() const {
    return m_color;
}

void UIText::render() {
    UIWidget::render();
    if (!m_visible) return;
    
    DrawTextEx(m_font, m_text.c_str(), m_anchor_position, m_fontSize, 1.0f, m_color);
}

UIImage::UIImage()
    : m_texture({0}),
      m_scale(1.0f),
      m_tint(WHITE),
      m_ownsTexture(false),
      m_sourceRect({0, 0, 0, 0}),
      m_useSourceRect(false) {
    updateAnchorPosition();
}

UIImage::UIImage(const std::string& texturePath, const Vector2& position)
    : m_texturePath(texturePath),
      m_scale(1.0f),
      m_tint(WHITE),
      m_ownsTexture(true),
      m_sourceRect({0, 0, 0, 0}),
      m_useSourceRect(false)
{
    m_position = position;
    m_texture = LoadTexture(texturePath.c_str());
    m_size = {static_cast<float>(m_texture.width), static_cast<float>(m_texture.height)};

    updateAnchorPosition();
}

UIImage::UIImage(const Texture2D& texture, const Vector2& position)
    : m_texture(texture),
      m_scale(1.0f),
      m_tint(WHITE),
      m_ownsTexture(false),
      m_sourceRect({0, 0, 0, 0}),
      m_useSourceRect(false)
{
    m_position = position;
    m_size = {static_cast<float>(texture.width * m_scale), static_cast<float>(texture.height * m_scale)};

    updateAnchorPosition();
}

UIImage::~UIImage() {
    if (m_ownsTexture && m_texture.id != 0) {
        UnloadTexture(m_texture);
    }
}

void UIImage::setTexture(const Texture2D& texture) {
    if (m_ownsTexture && m_texture.id != 0) {
        UnloadTexture(m_texture);
    }
    m_texture = texture;
    m_ownsTexture = false;
    m_size = {static_cast<float>(texture.width * m_scale), static_cast<float>(texture.height * m_scale)};
}

void UIImage::setTexturePath(const std::string& path) {
    if (m_ownsTexture && m_texture.id != 0) {
        UnloadTexture(m_texture);
    }
    m_texturePath = path;
    m_texture = LoadTexture(path.c_str());
    m_ownsTexture = true;
    if (!m_useSourceRect) {
        m_size = {static_cast<float>(m_texture.width * m_scale), static_cast<float>(m_texture.height * m_scale)};
    }
}

void UIImage::setScale(float scale) {
    m_scale = scale;
    m_size = {static_cast<float>(m_texture.width * m_scale), static_cast<float>(m_texture.height * m_scale)};
}

void UIImage::setTint(Color tint) {
    m_tint = tint;
}

void UIImage::setSourceRect(const Rectangle& rect) {
    m_sourceRect = rect;
    m_useSourceRect = true;
    m_size = {rect.width * m_scale, rect.height * m_scale};
}

void UIImage::clearSourceRect() {
    m_useSourceRect = false;
    m_size = {static_cast<float>(m_texture.width * m_scale), static_cast<float>(m_texture.height * m_scale)};
}

Texture2D UIImage::getTexture() const {
    return m_texture;
}

float UIImage::getScale() const {
    return m_scale;
}

Color UIImage::getTint() const {
    return m_tint;
}

Rectangle UIImage::getSourceRect() const {
    return m_sourceRect;
}

bool UIImage::hasSourceRect() const {
    return m_useSourceRect;
}

void UIImage::render() {
    UIWidget::render();
    if (!m_visible || m_texture.id == 0) return;
    
    if (m_useSourceRect) {
        DrawTexturePro(m_texture, m_sourceRect, 
                       {m_anchor_position.x, m_anchor_position.y, m_sourceRect.width * m_scale, m_sourceRect.height * m_scale},
                       {0, 0}, 0.0f, m_tint);
    } else {
        DrawTextureEx(m_texture, m_anchor_position, 0.0f, m_scale, m_tint);
    }
}

UIButton::UIButton()
    :
      m_text(""),
      m_normalColor({66, 66, 66, 255}),
      m_hoverColor({88, 88, 88, 255}),
      m_pressedColor({44, 44, 44, 255}),
      m_disabledColor({33, 33, 33, 255}),
      m_textColor(WHITE),
      m_font(GetFontDefault())
    {
    m_size = {100, 30};
    updateAnchorPosition();
}

UIButton::UIButton(const std::string& text, const Vector2& position, const Vector2& size)
    :
      m_text(text),
      m_normalColor({66, 66, 66, 255}),
      m_hoverColor({88, 88, 88, 255}),
      m_pressedColor({44, 44, 44, 255}),
      m_disabledColor({33, 33, 33, 255}),
      m_textColor(WHITE),
      m_font(GetFontDefault())
    {
    m_position = position;
    m_size = size;
    updateAnchorPosition();
}

void UIButton::setText(const std::string& text) {
    m_text = text;
}

void UIButton::setClickCallback(ClickCallback callback) {
    m_clickCallback = callback;
}

void UIButton::setColors(Color normal, Color hover, Color pressed, Color disabled) {
    m_normalColor = normal;
    m_hoverColor = hover;
    m_pressedColor = pressed;
    m_disabledColor = disabled;
}

void UIButton::setTextColor(Color color) {
    m_textColor = color;
}

std::string UIButton::getText() const {
    return m_text;
}

void UIButton::update(float deltaTime) {
    UIWidget::update(deltaTime);
    
    if (!m_enabled || !m_visible) return;
    
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && containsPoint(GetMousePosition())) {
        onMouseDown();
    }
    
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        if (m_state == WidgetState::PRESSED && containsPoint(GetMousePosition()) && m_clickCallback) {
            m_clickCallback();
        }
        onMouseUp();

    }
}

void UIButton::render() {
    UIWidget::render();
    if (!m_visible) return;
    
    Color currentColor = m_normalColor;
    if (!m_enabled) {
        currentColor = m_disabledColor;
    } else {
        switch (m_state) {
            case WidgetState::HOVER:
                currentColor = m_hoverColor;
                break;
            case WidgetState::PRESSED:
                currentColor = m_pressedColor;
                break;
            default:
                currentColor = m_normalColor;
        }
    }
    if (m_hasBack) {
        Rectangle rect = {m_position.x, m_position.y, m_size.x, m_size.y};
        DrawRectangleRounded(rect, 0.3f, 2, currentColor);
    }
    
    Vector2 textSize = MeasureTextEx(m_font, m_text.c_str(), 14, 1.0f);
    Vector2 textPos = {
        m_anchor_position.x + (m_size.x - textSize.x) / 2,
        m_anchor_position.y + (m_size.y - textSize.y) / 2
    };
    DrawTextEx(m_font, m_text.c_str(), textPos, 14, 1.0f, m_textColor);
}

void UIButton::onMouseDown() {
    UIWidget::onMouseDown();
}

void UIButton::onMouseUp() {
    UIWidget::onMouseUp();
}

void UIButton::setHasBack(bool has) {
    m_hasBack = has;
}
} // namespace Engine::UI