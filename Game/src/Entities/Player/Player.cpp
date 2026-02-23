//
// Created by Administrator on 2026/2/19.
//

#include "Player.h"

#include "PlayerAnimationStateMachine.h"
#include "res.h"
#include "Utils/AssetManager/AssetManager.h"

Player::Player(RVector2 pos, RVector2 size, RVector2 scale, float rotation, RColor color)
    : Sprite(pos, size, scale, rotation, color)
{
}

Player::Player()
    : Sprite()
{
    size_=RVector2{32,64};
    stateMachine_=std::make_unique<PlayerAnimationStateMachine>(this,PlayerAnimationStateType::IDLE);
}

bool Player::init() {
    Sprite::init();
    addState(PlayerStateType::Normal);
    addState(PlayerStateType::Adult);
    setFlipX(true);
    setFlipY(true);
    // addState(PlayerStateType::Dead);
    // addState(PlayerStateType::Crouch);
    switchAnimationState(PlayerAnimationStateType::IDLE);
    return true;
}

void Player::update(float deltaTime) {
    Sprite::update(deltaTime);
    keyControlHandle(deltaTime);
    stateMachine_->update(deltaTime);
}

void Player::render() {
    Sprite::render();
    //绘制玩家坐标为中心的矩形范围
    DrawRectangleLinesEx(getBounds(), 1, YELLOW);

    //精灵图从角色左下角开始画保证贴合碰撞框底部
    RVector2 player_sprite_game_size{player_texture_rect_.width*2,player_texture_rect_.height*2};
    RRectangle sprite_rect={position_.x-player_sprite_game_size.x/2,position_.y - player_sprite_game_size.y + getBounds().height/2,player_sprite_game_size.x,player_sprite_game_size.y};
    DrawPaper2D(player_texture_rect_,sprite_rect,RVector2{0,0});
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
    stateMachine_->changeState(state);
}

