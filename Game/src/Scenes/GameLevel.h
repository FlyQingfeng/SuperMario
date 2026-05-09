#pragma once

#include "Engine.h"
#include "Game/Game.h"

class Player;

namespace Game {
    class SuperMarioGame;
}

class GameLevel : public Engine::SceneBase2D {
public:
    GameLevel(Engine::GameBase2D* gameBase, Engine::Json::JsonObject json);

    bool init() override;
    void update(double deltaTime) override;
    void render() override;
    void destroy() override;
    ~GameLevel() override;

    Game::SuperMarioGame* getGame() override;

protected:
    void loadGameObjectForJson();


    template<class T>
    void loadGameObjectsForJson(std::string type_name, Engine::Json::JsonObject json) {
        static_assert( std::is_base_of_v<Engine::GameObject, T>, "T 必须继承自 GameObject ");
        Engine::Json::JsonArray ground_array = json.get(type_name).toArray();
        for (int i = 0; i < ground_array.size(); i++) {
            auto json_obj = ground_array.get(i).toObject();
            // ENGINE_LOG_DEBUG("json : {}", json_obj.toString().c_str());
            RVector2 pos;
            pos = RVector2{(float)json_obj.get("x").asInt(), (float)json_obj.get("y").asInt()};
            // ENGINE_LOG_DEBUG("pos : ({},{})",pos.x, pos.y);
            RVector2 size = RVector2{};
            size.x = json_obj.get("width").asInt();
            size.y = json_obj.get("height").asInt();
            Ref<T> obj = createGameObject<T>(type_name + std::to_string(i));
            obj->setPosition(pos.x, pos.y);
            obj->setSize(size.x, size.y);
        }
    }

private:
    Engine::Json::JsonObject level_json_;
    Ref<Player> player_;
    Ref<const RTexture> tilesetTexture_;
};