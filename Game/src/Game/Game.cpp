#include "Game.h"

#include "Scenes/GameLevel.h"
#include "Scenes/MainUIScene.h"

namespace Game {
    SuperMarioGame& SuperMarioGame::instance() {
        static SuperMarioGame instance;
        return instance;
    }

    SuperMarioGame::SuperMarioGame() {
    }

    SuperMarioGame::~SuperMarioGame() {
    }

    bool SuperMarioGame::initialize() {
        GameBase2D::initialize();
        std::string level_name = "start";
        auto level =  loadLevel(level_name);
        if (!level) {
            ENGINE_LOG_ERROR("加载关卡失败:{}", level_name);
            return false;
        }
        setCurrentScene(level);
        return true;
    }

    void SuperMarioGame::update(float deltaTime) {
        GameBase2D::update(deltaTime);
        Engine::AudioManager::Instance().UpdateMusic();
    }

    void SuperMarioGame::render() {
        GameBase2D::render();
    }

    void SuperMarioGame::shutdown() {
        GameBase2D::shutdown();
        Engine::AudioManager::Instance().Shutdown();
    }

    void SuperMarioGame::loadAssets() {
        GameBase2D::loadAssets();

        for (auto path : Engine::FileUtils::GetAllFiles(GAME_RESOURCES_PATH "/graphics")) {
            std::string name = path.stem().string() + ".png";
            ENGINE_LOG_DEBUG("加载图片资源:{}", name)
            auto texture = Engine::AssetManager::instance().loadTexture(name,GAME_RESOURCES_PATH "/graphics");
            if (texture == nullptr) {
                ENGINE_LOG_ERROR("加载图片资源失败:{}", name)
            }
            textures_.push_back(texture);
        }
    }

    Ref<Engine::SceneBase> SuperMarioGame::loadLevel(const std::string& name) {
        if (name == "start") {
            auto scene = std::make_shared<MainUIScene>(this);
            if (scene->init()) {
                return scene;
            }
        }else{
            std::string levelPath = std::string(GAME_ASSETS_PATH) + "/data/maps/" + name + ".json";
            ENGINE_LOG_DEBUG("关卡路径: {}",levelPath.c_str());
            if (Engine::FileUtils::Exists(levelPath)) {
                Engine::Json::JsonValue level_json = Engine::FileUtils::LoadJSON(levelPath);
                Ref<GameLevel> level = std::make_shared<GameLevel>(this,level_json.toObject());
                level ->init();
                return level;
            }else {
                ENGINE_LOG_ERROR("关卡未找到:{}", levelPath.c_str());
            }
        }
        return nullptr;
    }

} // namespace Game