#include "MainUIScene.h"
#include "res.h"

bool MainUIScene::init() {
    if (!SceneBase2D::init()) return false;

    backTexture_ = Engine::AssetManager::instance().loadTexture("graphics/level_1.png");
    if (backTexture_ == nullptr) {
        ENGINE_LOG_ERROR("加载背景图片失败");
        return false;
    }

    titleScreenTexture_ = Engine::AssetManager::instance().loadTexture("graphics/title_screen.png");
    if (titleScreenTexture_ == nullptr) {
        ENGINE_LOG_ERROR("加载标题图片失败");
        return false;
    }

    backgroundImage_ = std::make_shared<Engine::UI::UIImage>(
        *const_cast<RTexture*>(backTexture_.get()),
        Vector2{0, 0}
    );
    backgroundImage_->setScale(Res::SCALE);
    Engine::UI::UIManager::getInstance().addWidget(backgroundImage_);

    float buttonWidth = 200;
    float buttonHeight = 50;
    float screenWidth = static_cast<float>(GetScreenWidth());
    float x = (screenWidth - buttonWidth) / 2;
    float y = 300;

    startButton_ = std::make_shared<Engine::UI::UIButton>(
        "Start Game",
        Vector2{x, y},
        Vector2{buttonWidth, buttonHeight}
    );
    startButton_->setClickCallback([]() {
        ENGINE_LOG_INFO("Start button clicked!");
    });
    Engine::UI::UIManager::getInstance().addWidget(startButton_);

    exitButton_ = std::make_shared<Engine::UI::UIButton>(
        "Exit",
        Vector2{x, y + 70},
        Vector2{buttonWidth, buttonHeight}
    );
    exitButton_->setClickCallback([]() {
        ENGINE_LOG_INFO("Exit button clicked!");
    });
    Engine::UI::UIManager::getInstance().addWidget(exitButton_);

    ENGINE_LOG_DEBUG("初始化 MainUIScene")
    return true;
}

void MainUIScene::update(double deltaTime) {
    SceneBase2D::update(deltaTime);
}

void MainUIScene::render() {
    // if (backTexture_) {
    //     backTexture_->Draw(RVector2{0, 0}, 0, Res::SCALE, WHITE);
    // }
    //
    // if (titleScreenTexture_) {
    //     float title_width = 176;
    //     float title_height = 88;
    //     RRectangle source_rect = RRectangle{1, 60, title_width, title_height};
    //     float x = static_cast<float>(GetScreenWidth()) / 2.0 - source_rect.width * Res::SCALE / 2.0;
    //     RRectangle dest_rect = RRectangle{x, 90, title_width * Res::SCALE, title_height * Res::SCALE};
    //     titleScreenTexture_->Draw(source_rect, dest_rect, {0, 0}, 0, WHITE);
    // }

    SceneBase2D::render();
}

void MainUIScene::destroy() {
    SceneBase2D::destroy();
    Engine::UI::UIManager::getInstance().clearWidgets();
}

MainUIScene::~MainUIScene() {
}