//
// Created by Administrator on 2026/2/19.
//

#include "Player.h"

#include "PlayerAnimationStateMachine.h"
#include "res.h"
#include "Utils/AssetManager/AssetManager.h"

Player::Player(Vector2 pos, Vector2 size, Vector2 scale, float rotation, Color color)
    : Sprite(pos, size, scale, rotation, color)
{
}

Player::Player()
    : Sprite()
{
    size_={32,64};
    stateMachine_=std::make_unique<PlayerAnimationStateMachine>(this,PlayerAnimationStateType::IDLE);
}

bool Player::init() {
    Sprite::init();
    addState(PlayerStateType::Normal);
    addState(PlayerStateType::Adult);
    stateMachine_->changeState(PlayerAnimationStateType::WALK);
    return true;
}

void Player::update(float deltaTime) {
    Sprite::update(deltaTime);
    stateMachine_->update(deltaTime);
}

void Player::render() {
    Sprite::render();
    DrawTexturePro( paper2D_, {player_texture_start_x_+player_texture_rect_.x,player_texture_rect_.y,player_texture_rect_.width,player_texture_rect_.height}, getBounds(), Vector2{0,0}, rotation_, color_);
}

void Player::destroy() {
    Sprite::destroy();
}

Player::~Player() {
}

Texture Player::loadPaper2D() {
    Sprite::loadPaper2D();
    auto texture = Engine::AssetManager::instance().loadTexture("mario_bros.png");
    return *texture.get();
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

