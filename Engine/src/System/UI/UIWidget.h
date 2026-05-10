#pragma once

#include <string>
#include <memory>
#include <vector>
#include <functional>
#include "raylib.h"

namespace Engine::UI {

enum class WidgetState {
    NORMAL,
    HOVER,
    PRESSED,
    DISABLED
};

//对其方式
enum class Alignment {
    TOP_LEFT,
    TOP_CENTER,
    TOP_RIGHT,
    MIDDLE_LEFT,
    MIDDLE_CENTER,
    MIDDLE_RIGHT,
    BOTTOM_LEFT,
    BOTTOM_CENTER,
    BOTTOM_RIGHT
};

class UIWidget : public std::enable_shared_from_this<UIWidget> {
public:
    UIWidget();
    virtual ~UIWidget() = default;

    virtual void update(float deltaTime);
    virtual void render();

    void setAlignment(const Alignment& alignment);
    void setPosition(const Vector2& position);
    void setSize(const Vector2& size);
    void setVisible(bool visible);
    void setEnabled(bool enabled);
    void setParent(std::shared_ptr<UIWidget> parent);
    virtual void addChild(std::shared_ptr<UIWidget> child);
    void removeChild(std::shared_ptr<UIWidget> child);

    Vector2 getPosition() const;
    Vector2 getAnchorPosition() const;
    Vector2 getSize() const;
    bool isVisible() const;
    bool isEnabled() const;
    std::shared_ptr<UIWidget> getParent() const;
    const std::vector<std::shared_ptr<UIWidget>>& getChildren() const;

    virtual bool containsPoint(Vector2 point) const;
    virtual void onMouseEnter();
    virtual void onMouseLeave();
    virtual void onMouseDown();
    virtual void onMouseUp();
    virtual void onFocus();
    virtual void onBlur();

    void updateAnchorPosition();

protected:
    Vector2 m_position;
    Vector2 m_anchor_position;
    Vector2 m_size;
    bool m_visible;
    bool m_enabled;
    bool m_hasFocus;
    WidgetState m_state;
    Alignment m_alignment;
    std::weak_ptr<UIWidget> m_parent;
    std::vector<std::shared_ptr<UIWidget>> m_children;
};

} // namespace Engine::UI