#pragma once
#include "Actor/Actor.h"
#include "cJSON.h"
#include <array>

class Player : public Feather2D::Actor {
    DECLARE_GAMEOBJECT_CLASS_AS(Player, "Player")
  public:
    bool bind(Texture2D image, cJSON *config);
    void spawn(Vector2 feet);
    bool move(float dt, int direction, bool pressed, bool held, bool run);
    void land(float floor);
    void setBig(bool value);
    bool isBig() const { return big; }
    void bounce();
    void hitCeiling(float bottom);
    void hitWall(float x);
    void render() override;
    float velocityY() const { return vy; }
    bool onFloor() const { return grounded; }

  private:
    using Frames = std::array<Rectangle, 7>;
    Frames smallFrames{}, bigFrames{};
    bool big = false;
    float transformTime = 0;
    float vx = 0, vy = 0, grace = 0, buffer = 0, stride = 0;
    bool grounded = false;
    int facing = 1;
};
