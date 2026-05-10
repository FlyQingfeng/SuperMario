#pragma once

#include "UIWidget.h"
#include <string>

namespace Engine::UI {

class UIText : public UIWidget {
    DECLARE_WIDGET_TYPE(UIText)
public:
    UIText();
    UIText(const std::string& text, const Vector2& position);
    UIText(const std::string& text, const Vector2& position, int fontSize, Color color);
    
    void setText(const std::string& text);
    void setFontSize(int fontSize);
    void setColor(Color color);
    void setFont(Font font);
    
    std::string getText() const;
    int getFontSize() const;
    Color getColor() const;
    
    void render() override;

private:
    std::string m_text;
    int m_fontSize;
    Color m_color;
    Font m_font;
};

class UIImage : public UIWidget {
    DECLARE_WIDGET_TYPE(UIImage)
public:
    UIImage();
    UIImage(const std::string& texturePath, const Vector2& position);
    UIImage(const Texture2D& texture, const Vector2& position);
    ~UIImage() override;
    
    void setTexture(const Texture2D& texture);
    void setTexturePath(const std::string& path);
    void setScale(float scale);
    void setTint(Color tint);
    void setSourceRect(const Rectangle& rect);
    void clearSourceRect();
    
    Texture2D getTexture() const;
    float getScale() const;
    Color getTint() const;
    Rectangle getSourceRect() const;
    bool hasSourceRect() const;
    
    void render() override;

private:
    Texture2D m_texture;
    std::string m_texturePath;
    float m_scale;
    Color m_tint;
    bool m_ownsTexture;
    Rectangle m_sourceRect;
    bool m_useSourceRect;
};


class UIButton : public UIWidget {
    DECLARE_WIDGET_TYPE(UIButton)
public:
    using ClickCallback = std::function<void()>;
    
    UIButton();
    UIButton(const std::string& text, const Vector2& position, const Vector2& size);
    
    void setText(const std::string& text);
    void setClickCallback(ClickCallback callback);
    void setColors(Color normal, Color hover, Color pressed, Color disabled);
    void setTextColor(Color color);
    
    std::string getText() const;
    
    void update(float deltaTime) override;
    void render() override;
    void onMouseDown() override;
    void onMouseUp() override;

    void setHasBack(bool has);

private:
    bool m_hasBack = true;
    std::string m_text;
    ClickCallback m_clickCallback;
    Color m_normalColor;
    Color m_hoverColor;
    Color m_pressedColor;
    Color m_disabledColor;
    Color m_textColor;
    Font m_font;
};

} // namespace Engine::UI