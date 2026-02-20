//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIOPROJECT_LEVEL1_H
#define SUPERMARIOPROJECT_LEVEL1_H
#include <unordered_map>

#include "Scene/SceneBase.h"
#include "cJSON.h"

class GameLevel : public Engine::SceneBase{
public:
    GameLevel(cJSON *json);

    bool init() override;

    void update(double deltaTime) override;

    void render() override;

    void destroy() override;

    ~GameLevel() override;

protected:
    void loadGameObjectForJson();
private:
    cJSON *level_json_;
    std::vector<Ref<Engine::GameObject>> gameObjects_;



};


#endif //SUPERMARIOPROJECT_LEVEL1_H