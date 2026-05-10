#pragma once

#include <string>
#include <memory>
#include <map>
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
        static constexpr std::string_view Type = "UIWidget";

        virtual std::string_view getTypeName() const {
            return Type;
        }

    public:
        UIWidget();

        virtual ~UIWidget() = default;

        virtual void update(float deltaTime);

        virtual void render();

        void setAlignment(const Alignment &alignment);

        void setPosition(const Vector2 &position);

        void setSize(const Vector2 &size);

        void setVisible(bool visible);

        void setEnabled(bool enabled);

        void setParent(const std::shared_ptr<UIWidget> &parent);

        virtual bool addChild(std::shared_ptr<UIWidget> child);

        virtual bool addChild(std::string name, std::shared_ptr<UIWidget> child);

        virtual std::shared_ptr<UIWidget> findChild(const std::string &name);

        void removeChild(const std::shared_ptr<UIWidget> &child);

        Vector2 getPosition() const;

        Vector2 getAnchorPosition() const;

        Vector2 getSize() const;

        bool isVisible() const;

        bool isEnabled() const;

        std::shared_ptr<UIWidget> getParent() const;

        const std::vector<std::shared_ptr<UIWidget> > &getChildren() const;

        virtual bool containsPoint(Vector2 point) const;

        virtual void onMouseEnter();

        virtual void onMouseLeave();

        virtual void onMouseDown();

        virtual void onMouseUp();

        virtual void onFocus();

        virtual void onBlur();

        void updateAnchorPosition();


        void setName(std::string name);
        std::string getName() const;
    protected:
        // 属性
        std::string m_name;

        Vector2 m_position;
        Vector2 m_anchor_position;
        Vector2 m_size;
        bool m_visible;
        bool m_enabled;
        bool m_hasFocus;
        WidgetState m_state;
        Alignment m_alignment;
        std::weak_ptr<UIWidget> m_parent;
        std::vector<std::shared_ptr<UIWidget> > m_children;
        std::map<std::string, std::weak_ptr<UIWidget> > m_children_map;
    };

    #define DECLARE_WIDGET_TYPE(type) \
    public: \
    static constexpr std::string_view Type = #type; \
    virtual std::string_view getTypeName() const override { \
    return Type; \
    }

} // namespace Engine::UI
