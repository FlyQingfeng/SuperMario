//
// Created by Administrator on 2026/2/19.
//

#include "Player.h"

#include "PlayerAnimationStateMachine.h"
#include "res.h"
#include "Component/GravityComponent.h"
#include "Component/PhysicsBody2D.h"
#include "Component/Transform2D.h"
#include "Game/Game.h"
#include "Utils/AssetManager/AssetManager.h"

bool Player::checkCollision(const Engine::Sprite *other) const {
    return Sprite::checkCollision(other);
}

void Player::collisionHandle(const Engine::Sprite *other) {
    RRectangle collision_box=getBounds();
    RRectangle other_collision_box=other->getBounds();

    has_collision_=true;

    float top=collision_box.y;
    float bottom=collision_box.y+collision_box.height;
    float left=collision_box.x;
    float right=collision_box.x+collision_box.width;

    float top_other=other_collision_box.y;
    float bottom_other=other_collision_box.y+other_collision_box.height;
    float left_other=other_collision_box.x;
    float right_other=other_collision_box.x+other_collision_box.width;

    bool form_top = top <= top_other;
    bool form_bottom = bottom >= bottom_other;
    bool form_right = right >= right_other;
    bool form_left = left <= left_other;
    // ENGINE_LOG_DEBUG("碰撞 ");

    if (form_top) {
        ENGINE_LOG_DEBUG("碰撞顶边缘 ");
    }else if (form_left) {
        ENGINE_LOG_DEBUG("碰撞左边缘 ");
    }else if (form_right) {
        ENGINE_LOG_DEBUG("碰撞右边缘 ");
    }
    else if (form_bottom) {
        ENGINE_LOG_DEBUG("碰撞底边缘 ");
    }
}

void Player::clearCollision() {
    has_collision_=false;
}

Player::Player(RVector2 pos, RVector2 size, RVector2 scale, float rotation, RColor color)
    : Sprite(pos, size, scale, rotation, color)
{
}

Player::Player()
    : Sprite()
{
    size_=RVector2{32,64};
    animationStateMachine_=std::make_unique<PlayerAnimationStateMachine>(this,PlayerAnimationStateType::IDLE);
}

bool Player::init() {
    Sprite::init();
    //配置2d刚体
    auto physics_body = std::make_shared<Engine::Component2D::PhysicsBody2D>();
    // physics_body->setMass(100000.f);
    physics_body->setIsStatic(false);
    physics_body->setVelocity(RVector2{0,0});
    if (addComponent(physics_body)) {
        physics_body_component_=getComponent<Engine::Component2D::PhysicsBody2D>();
    }
    auto gravity_comp = std::make_shared<Engine::Component2D::GravityComponent>();
    gravity_comp->setGravityScale(30);
    if (addComponent(gravity_comp)) {
        gravity_component_=getComponent<Engine::Component2D::GravityComponent>();
    }

    addState(PlayerStateType::Normal);
    addState(PlayerStateType::Adult);
    switchAnimationState(PlayerAnimationStateType::IDLE);
    return true;
}

void Player::update(float deltaTime) {
    Sprite::update(deltaTime);
    keyControlHandle(deltaTime);
    animationStateMachine_->update(deltaTime);
}

void Player::render() {
    // Sprite::render();
    //绘制玩家坐标为中心的矩形范围
    DrawRectangleLinesEx(getBounds(), 1, YELLOW);

    //精灵图从角色左下角开始画保证贴合碰撞框底部
    RVector2 player_sprite_game_size{player_texture_rect_.width*2,player_texture_rect_.height*2};
    RVector2 pos=getPosition();
    RRectangle sprite_rect={pos.x-player_sprite_game_size.x/2,pos.y - player_sprite_game_size.y + getBounds().height/2,player_sprite_game_size.x,player_sprite_game_size.y};
    RRectangle source_rect={player_texture_rect_.x+80,player_texture_rect_.y,player_texture_rect_.width,player_texture_rect_.height};

    DrawPaper2D(source_rect,sprite_rect,RVector2{0,0});
    Game::SuperMarioGame::instance().getCamera2D().BeginUIMode();
    raylib::DrawText(std::format("pos:({},{})",getTransform()->getPosition().x,getTransform()->getPosition().y),10,10,20,WHITE);
    raylib::DrawText(std::format("speed:({},{})",getPhysicsBodyComponent()->getVelocity().x,getPhysicsBodyComponent()->getVelocity().y),10,30,20,WHITE);
    raylib::DrawText(std::format("state:{}",(int)animationStateMachine_->getCurrentStateType()),10,50,20,WHITE);
    Game::SuperMarioGame::instance().getCamera2D().EndUIMode();
}

void Player::destroy() {
    Sprite::destroy();
}

Player::~Player() {
}

Ref<const RTexture>  Player::loadPaper2D() {
    Sprite::loadPaper2D();
    auto texture = Engine::AssetManager::instance().loadTexture("mario_bros.png");
    return texture;
}

void Player::shoot() {
    if (!hasState(PlayerStateType::Fire) || !hasState(PlayerStateType::Adult)) return;

}

void Player::keyControlHandle(float deltaTime) {
    if (IsKeyPressed(KEY_F)) {
        switchAnimationState(PlayerAnimationStateType::SHOOT);
    }
    if (IsKeyDown(KEY_SPACE)) {
        jump();
    }
    float speed=10000;
    if (IsKeyDown(KEY_A)) {
        setFlipX(true);
        addMoveInput({-speed,0});
    }else if ( IsKeyDown(KEY_D)) {
        setFlipX(false);
        addMoveInput({speed,0});
    }else if (IsKeyDown(KEY_W)) {
        addMoveInput({0,-speed});
    }else if (IsKeyDown(KEY_S)) {
        addMoveInput({0,speed});
    }
    else {
        has_move_input=false;
        getPhysicsBodyComponent()->setVelocity(RVector2{0,0});
    }
}

bool Player::isMutex(PlayerStateFlag flag, PlayerStateFlag add_flag_value) {
    for (const auto& mutex_rule : mutex_list_) {
        PlayerStateFlag flag1_value = static_cast<PlayerStateFlag>(mutex_rule.flag1);
        PlayerStateFlag flag2_value = static_cast<PlayerStateFlag>(mutex_rule.flag2);

        bool flag_has_f1 = (flag & flag1_value) != 0;
        bool flag_has_f2 = (flag & flag2_value) != 0;
        bool adding_f1 = (add_flag_value & flag1_value) !=0;
        bool adding_f2 = (add_flag_value & flag2_value) !=0;

        if ((flag_has_f1 && adding_f2) || (flag_has_f2 && adding_f1)) {
            return true;
        }
    }
    return false;
}

void Player::onUpdateState(PlayerStateType state) {
    if (player_size_map_.find(state) == player_size_map_.end()) return;
    Vector2 new_size = player_size_map_[state];
    setSize(new_size.x,new_size.y);
}

bool Player::onAddState(PlayerStateType state) {
    if (isMutex(state_flag_, static_cast<PlayerStateFlag>(state))) {
        return false;
    }
    return true;
}

bool Player::onRemoveState(PlayerStateType state) {
    return true;
}

void Player::switchAnimationState(PlayerAnimationStateType state) {
    animationStateMachine_->changeState(state);
}

void Player::addMoveInput(RVector2 input) {
    if (input.x == 0 && input.y == 0) return;
    has_move_input=true;
    // getPhysicsBodyComponent()->setVelocity(input);
    getPhysicsBodyComponent()->applyForce(input);
}



void Player::jump() {
    getPhysicsBodyComponent()->applyForce(RVector2{0,-2000});
    switchAnimationState(PlayerAnimationStateType::JUMP);
}

void Player::stopJump() {
    switchAnimationState(PlayerAnimationStateType::IDLE);
}

