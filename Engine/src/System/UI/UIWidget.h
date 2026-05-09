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

class UIWidget : public std::enable_shared_from_this<UIWidget> {
public:
    UIWidget();
    virtual ~UIWidget() = default;

    virtual void update(float deltaTime);
    virtual void render();

    void setPosition(const Vector2& position);
    void setSize(const Vector2& size);
    void setVisible(bool visible);
    void setEnabled(bool enabled);
    void setParent(std::shared_ptr<UIWidget> parent);
    void addChild(std::shared_ptr<UIWidget> child);
    void removeChild(std::shared_ptr<UIWidget> child);

    Vector2 getPosition() const;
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

protected:
    Vector2 m_position;
    Vector2 m_size;
    bool m_visible;
    bool m_enabled;
    bool m_hasFocus;
    WidgetState m_state;
    std::weak_ptr<UIWidget> m_parent;
    std::vector<std::shared_ptr<UIWidget>> m_children;
};

} // namespace Engine::UI