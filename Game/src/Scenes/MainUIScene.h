#pragma once

#include "Engine.h"

class MainUIScene : public Engine::SceneBase2D {
public:
    using Engine::SceneBase2D::SceneBase2D;

    bool init() override;
    void update(double deltaTime) override;
    void render() override;
    void destroy() override;
    ~MainUIScene() override;

private:
    Ref<const RTexture> backTexture_;
    Ref<const RTexture> titleScreenTexture_;
    std::shared_ptr<Engine::UI::UIImage> backgroundImage_;
    std::shared_ptr<Engine::UI::UIButton> startButton_;
    std::shared_ptr<Engine::UI::UIButton> exitButton_;
};