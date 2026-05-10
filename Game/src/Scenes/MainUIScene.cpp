#include "MainUIScene.h"
#include "res.h"
#include "Game/Game.h"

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

    //创建Ui
    main_ui_ = std::make_shared<Engine::UI::UIWidget>();
    main_ui_->setSize(RVector2{static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())});
    Engine::UI::UIManager::getInstance().addWidget(main_ui_);

    auto backgroundImage_ = std::make_shared<Engine::UI::UIImage>(
        *const_cast<RTexture*>(backTexture_.get()),
        Vector2{0, 0}
    );
    backgroundImage_->setScale(Res::SCALE);
    main_ui_->addChild(backgroundImage_);

    auto titleScreenImage_ = std::make_shared<Engine::UI::UIImage>(
        *const_cast<RTexture*>(titleScreenTexture_.get()),
        Vector2{0, 0}
    );
    titleScreenImage_->setScale(Res::SCALE);
    titleScreenImage_->setSourceRect(Rectangle{1,60, 176, 88});
    titleScreenImage_->setPosition(RVector2{static_cast<float>(GetScreenWidth()/2) - titleScreenImage_->getSize().x/2, 30});
    main_ui_->addChild(titleScreenImage_);



    float buttonWidth = 200;
    float buttonHeight = 50;
    float screenWidth = static_cast<float>(GetScreenWidth());
    float x = (screenWidth - buttonWidth) / 2;
    float y = 300;
    auto btn_lay = std::make_shared<Engine::UI::UIVerticalLayout>(RVector2{0,0}, Vector2{buttonWidth, buttonHeight*2 + 20});
    btn_lay->setPosition({x,y});
    main_ui_->addChild(btn_lay);

    auto startButton_ = std::make_shared<Engine::UI::UIButton>(
        "Start Game",
        Vector2{0, 0},
        Vector2{0, buttonHeight}
    );
    startButton_->setHasBack(false);
    startButton_->setClickCallback([]() {
        auto level = Game::SuperMarioGame::instance().loadLevel("level_1");
        Game::SuperMarioGame::instance().setCurrentScene(level);
    });
    btn_lay->addChild(startButton_);

    auto exitButton_ = std::make_shared<Engine::UI::UIButton>(
        "Exit",
        Vector2{0, 0},
        Vector2{0, buttonHeight}
    );
    exitButton_->setHasBack(false);
    exitButton_->setClickCallback([]() {
        Engine::exitGame();
    });
    btn_lay->addChild(exitButton_);

    ENGINE_LOG_DEBUG("初始化 MainUIScene")
    // Engine::UI::UIManager::getInstance().showDebugInfo(true);
    return true;
}

void MainUIScene::update(double deltaTime) {
    SceneBase2D::update(deltaTime);
}

void MainUIScene::render() {
    SceneBase2D::render();
}

void MainUIScene::destroy() {
    SceneBase2D::destroy();
    Engine::UI::UIManager::getInstance().clearWidgets();
}

MainUIScene::~MainUIScene() {
}